# Secure BLE v1 key management

**Proposed policy.** Native BLE provides authenticated, encrypted transport. Each app enrollment has a separate 32-byte cryptographically random application pre-shared key (PSK) and a nonzero 16-byte random credential ID. A credential record binds the ID to one Android and ESP32 peer pair, the native peer identities, approved capabilities and status. Radios, advertisements, GATT UUIDs, and numeric pairing codes are insufficient as application enrollment credentials. [Architecture](security_architecture.md)

## Lifecycle

| Phase | Policy |
| --- | --- |
| Enrollment and provisioning | An authorized operator enables a time-bounded local enrollment action and confirms the intended physical cluster and phone. Select a protected provisioning channel after reviewing the firmware and its pairing capabilities. Transfer or generate the PSK and ID only through that verified procedure. Never derive the PSK from a passkey or use a shared fleet key. Unknown and disabled enrollment records are refused. |
| Storage | On Android, use a protected credential store such as an app-private PSK record wrapped by a non-exportable Android Keystore key, excluded from backup and transfer. On ESP32, require a device-protected store whose access, debug and erase behaviour is verified. Retain access only for the security adapter. Retrieve key material only for derivation and clear transient buffers where the runtime permits. |
| Connect and reconnect | Verify native peer protection, prove application identity with the PSK-based handshake, and derive fresh per-direction keys. Fresh local challenges must come from an initialized platform cryptographic RNG. Fail closed if secure randomness or credential access is unavailable. |
| Termination and endpoint restart | Drop session keys, challenges, ordering state and queued commands. Boot starts Disconnected. Load only successfully persisted, active enrollment records. Always perform a new handshake after reconnect or restart. Never restore an application session from storage. |
| Rotation and revocation | Authorize revocation locally. Mark the application credential inactive, invalidate active sessions, and revoke the associated native bond as required by the pairing design. Rotate by enrolling a fresh ID and PSK and retiring the old credential. Commit revocation durably before reporting success. Interrupted or ambiguous updates fail closed. Verify bounds for session invalidation and operation after restart. |
| Reset | An authorized reset clears enrollment records and applicable bonds through the chosen platform procedure. Reject all previously enrolled application identities until re-enrollment. Confirm erase and recovery on the actual devices. |
| Test and deployment separation | Fixtures use explicitly synthetic credentials and an in-memory store. Production artifacts must contain no fixture credentials or simulation routes to live actuators. Keep all real credentials, provisioning records, location data and raw crypto diagnostics outside public artifacts. |

Android Keystore support, Arduino storage and BLE stack choice, pairing method, out-of-band enrollment workflow, and reset and revocation procedures require platform and team confirmation. The native BLE identity bound to the enrollment must be verified at both endpoints. An enrollment credential proves possession of a shared secret. A compromised endpoint with access to that secret can impersonate the enrolled identity until revocation. [Android Keystore documentation](https://developer.android.com/privacy-and-security/keystore) · [Residual risks](residual_risks.md)

## Key schedule

Use HKDF with HMAC-SHA256 as specified by RFC 5869 and a standard library provider for HMAC. `PSK` is the 32-byte enrolled key, `ID` the raw 16-byte credential ID, `C` the 16-byte random client challenge, and `S` the raw 16-byte random server challenge used as session ID. Generate fresh nonzero challenges for each attempt. A server ID must differ from any currently pending or active ID on its endpoint. Generate a fresh ID or fail boundedly on a collision. A replayed hello cannot complete a new session without proof for its fresh server challenge.

| Key | Exact derivation |
| --- | --- |
| Handshake key | `HKDF-Expand(HKDF-Extract(32 zero bytes, PSK), ASCII("MotoSync/v1/handshake") || ID, 32)` |
| Session PRK | `HKDF-Extract(C || S, PSK)` |
| Android-to-ESP32 key | `HKDF-Expand(session PRK, ASCII("MotoSync/v1/c2s") || ID, 32)` |
| ESP32-to-Android key | `HKDF-Expand(session PRK, ASCII("MotoSync/v1/s2c") || ID, 32)` |

RFC 5869 argument order is salt then input key material for Extract, and PRK, info, output length for Expand. Strings are ASCII without terminating NUL. ClientFinish and ServerReady use the direction keys with the handshake domain. Application frames use the direction keys with the application domain. This separates both direction and handshake traffic. Long-lived secret compromise affects peer authentication and the derivability of prior application keys if the public challenges are known. Confidentiality and its assurance depend on verified native link security. [RFC 5869](https://www.rfc-editor.org/rfc/rfc5869) · [Wire specification](protocol_specification.md)
