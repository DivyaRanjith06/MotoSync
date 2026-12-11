# MotoSync Secure BLE v1 wire specification

This is a proposed new application protocol for authenticated, encrypted BLE. The legacy Android codec is the semantic reference for navigation, street, haptic, trip, fuel, and battery records. Legacy characteristic writes are excluded from live v1 operation. [Pinned codec](https://github.com/roboticengguseratvit/motosync/blob/7c669ad10e2320a89c30153a9535c22bd26370d5/app/src/main/java/com/example/motosync/Protocol.kt#L19) · [Architecture](security_architecture.md)

## Record layout

Each characteristic value carries exactly one record. Every unsigned multibyte numeric field uses little-endian encoding. Identifiers, challenges, UTF-8 and tags are literal byte strings. Serialize by field and validate before constructing a typed internal message. C++ object layout and Kotlin integer representation have no wire meaning.

| Offset | Bytes | Field |
| --- | ---: | --- |
| 0 | 1 | Version, `0x01` |
| 1 | 1 | Message type |
| 2 | 1 | Direction, `0x00` Android to ESP32 or `0x01` ESP32 to Android |
| 3 | 16 | Session ID, all zero only for ClientHello |
| 19 | 8 | Unsigned sequence. Handshake uses zero. Application traffic starts at one independently in each direction. |
| 27 | 2 | Payload byte count |
| 29 | L | Payload, exactly L bytes |
| 29 + L | 16 | First 16 bytes of HMAC-SHA256 |

The tag authenticates `ASCII(domain) || header || payload`, without terminators or separators beyond the literal domain. Use `MotoSync/v1/HS` for handshake and `MotoSync/v1/DATA` for application records. Check tags in constant time. `type`, direction, session ID, sequence and length are all covered. Check that the received characteristic and direction agree with the record and its expected role. ClientHello and ServerHello use the handshake key. ClientFinish, ServerReady and application records use the derived sender direction key. The derivation and credential binding are fixed in [Key management](key_management.md).

## Message table

The fixed header and tag cost **45 bytes**. ATT minimum is the record size plus three bytes for a Write Request or Handle Value Indication.

| Type | Message | Direction | Payload and validation | L | Record | ATT MTU minimum |
| --- | --- | --- | --- | ---: | ---: | ---: |
| `0x01` | ClientHello | Android → ESP32 | 16-byte credential ID followed by 16-byte client challenge | 32 | 77 | 80 |
| `0x02` | ServerHello | ESP32 → Android | Echo the client's 16-byte challenge. The session ID in the header is the server's fresh random challenge. | 16 | 61 | 64 |
| `0x03` | ClientFinish | Android → ESP32 | Empty. Proves possession of the current client direction key. | 0 | 45 | 48 |
| `0x04` | ServerReady | ESP32 → Android | Empty. Confirms receiver session readiness using the server direction key. | 0 | 45 | 48 |
| `0x10` | Navigation | Android → ESP32 | Direction byte `0` straight, `1` left, `2` right, `3` U-turn, `4` arrived, `5` wrong way, `255` off. Then u16 metres. Off requires zero distance and clears current guidance. | 3 | 48 | 51 |
| `0x11` | Street | Android → ESP32 | Strict UTF-8, no terminator. Empty clears the street. Truncate only at a code-point boundary. Reject invalid UTF-8 and ASCII control characters U+0000–U+001F and U+007F. An approved display policy may narrow admitted text further. | 0–20 | 45–65 | 48–68 |
| `0x12` | Vibration strength | Android → ESP32 | One percentage byte in `0–100`, subject to a tighter approved hardware limit. Updates configuration without triggering actuation. | 1 | 46 | 49 |
| `0x13` | Test buzz | Android → ESP32 | One byte, `1` left, `2` right or `3` U-turn. Requires explicit diagnostic authorization. | 1 | 46 | 49 |
| `0x14` | Trip | Android → ESP32 | u16 ETA minutes and u32 remaining metres. Maximum remaining metres is `2147483647`, matching the audited Android input domain. | 6 | 51 | 54 |
| `0x20` | Fuel | ESP32 → Android | Percentage byte `0–100` or fault sentinel `255`, then u16 range in kilometres. A sender emits zero range with a fault. A receiver requires this canonical form and suppresses the range for a fault. | 3 | 48 | 51 |
| `0x21` | Battery | ESP32 → Android | u16 tenths of a volt. Enforce the approved vehicle domain. Battery has no v1 numeric fault sentinel. Unavailable or invalid battery samples are withheld and previously received data ages out. | 2 | 47 | 50 |

Wire ranges constrain representation. Vehicle-specific plausibility bounds and freshness limits remain integration policy. Alert and other unassigned types are unsupported. Version, wire format, roles and limits are fixed for v1. A future version requires a separate reviewed specification.

## Ordered receive processing

1. Apply per-connection rate and size limits before copying or parsing. Require a 45–77 byte value, an allowed direction for the characteristic, and an exact declared length. Discard malformed payloads without trusted-state updates.
2. Check expected version, session and state. For ClientHello, check the fixed shape and look up the credential ID in a bounded enrollment registry. Use a generic failure externally. Check the MAC before dispatch or any replay-counter update.
3. For an authenticated application frame, compare the sequence as unsigned. Below expected is a replay drop that leaves counters for ordering and freshness unchanged. Above expected is a gap, which invalidates the session. At the expected sequence, consume the sequence once before applying type, payload and authorization checks. Authenticated semantic or policy rejections still consume that sequence. They update rejection counters only.
4. Dispatch only permitted, valid messages. Accepted application data refreshes the applicable timer in [Session state machine](session_state_machine.md). Invalid tags, stale sessions, duplicates, unsupported types and denied commands give no freshness credit.

Sequences `1` through `2^64 − 2` are usable. Zero is handshake-only and `2^64 − 1` is forbidden. Re-establish a session before either side needs a forbidden sequence. An authenticated application frame using a forbidden sequence invalidates the current session. Use a separate send counter for each direction. A locally queued record reserves a sequence only when submitted to the active serialized transport. A failed or ambiguous submission or timeout after reservation closes the session. Never reissue that record under a new sequence or carry pending actuation across reconnect. ATT completion confirms transport progress only.

## BLE transport and failure rules

- Use a dedicated secure GATT service with two new logical channels. Android writes with response to a protected receive characteristic. ESP32 sends indications on a protected transmit characteristic. Exact UUID assignments, attribute permissions and bond/peer checks need firmware agreement. Serialize outstanding work per direction, associate callbacks with the active connection and operation, and require successful transmit subscription before handshake.
- The default ATT MTU of **23** allows **20 bytes** of characteristic data and cannot hold the smallest v1 record. Negotiate and verify **ATT MTU ≥ 80** and effective value capacity **≥ 77 bytes in both directions**. Use the negotiated callback result, including Android's platform-specific MTU request behaviour. The same record cap applies at larger MTUs.
- v1 uses no application fragmentation, long writes, or prepared writes. If any prerequisite fails, terminate setup and surface the existing link failure status. Do not attempt legacy writes. If hardware cannot support the minimum, review a separately versioned bounded-fragmentation design before enabling that hardware.
- Bound pending handshake state to one attempt per connection. Bound frame queues, admission rate, deadlines and diagnostic storage by approved policy. On failure use a generic disconnect or unavailable indication with a redacted local reason class. Invalid tag and malformed-frame handling must stay within the configured rejection budget. No on-wire error or application acknowledgement is defined.

[Bluetooth ATT specification](https://www.bluetooth.com/wp-content/uploads/Files/Specification/HTML/Core-62/out/en/host/attribute-protocol--att-.html) · [Android MTU request reference](https://developer.android.com/reference/android/bluetooth/BluetoothGatt#requestMtu(int))
