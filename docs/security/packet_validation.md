# F1 packet validation and integration

## BLE compatibility

The Android encoders and decoders below are from audited commit `7c669ad10e2320a89c30153a9535c22bd26370d5`. The limits in the table describe the portable validators. The firmware handlers, notification lengths and transport properties still need confirmation. [Pinned Protocol.kt](https://github.com/roboticengguseratvit/motosync/blob/7c669ad10e2320a89c30153a9535c22bd26370d5/app/src/main/java/com/example/motosync/Protocol.kt) · [SEC-01 audit](audit_summary.md)

| Characteristic | Android evidence and validation |
| --- | --- |
| Navigation | Exactly 3 bytes. Direction is one of 0–5 or 255 (off). Distance spans the full unsigned little-endian 16-bit field in metres. |
| Street | 0–20 bytes in UTF-8. The validator requires complete Unicode scalar encodings. The current Android encoder can split a code point at 20 bytes. The receiver policy rejects ASCII C0 controls and DEL by default, with an explicit option to allow them. |
| Vibration strength | Exactly one byte, 0–100 percent. |
| Test buzz | Exactly one byte. Codes 1, 2 and 3 represent left, right and U-turn. |
| Trip | Exactly 6 bytes. ETA spans the unsigned 16-bit field in minutes. Remaining metres spans 0 through 2,147,483,647, the nonnegative range produced by the audited `Int` encoder. Both fields use little-endian encoding. |
| Fuel | At least 3 bytes. Percentage is 0–100 or the existing 255 fault marker. The unsigned 16-bit little-endian range is in kilometres. The adapter must handle the fault marker before using range as a valid estimate. |
| Battery | At least 2 bytes. The unsigned 16-bit little-endian value encodes voltage × 10. The validator accepts the full encoded range. |
| Unmapped ID | Reject as unsupported. The pinned notification handler supports fuel and battery. The audit shows an alert UUID declaration without a supported payload definition in that handler. |

Fuel and battery validation reads only the known prefix. The signed trip bound comes from the Android encoder. Fuel percentage and street control rules are explicit validation policy. Establish telemetry caps and any physical plausibility bounds with the target firmware before enabling them.

## UART contract and limits

```text
DATA,ax,ay,az,gx,gy,gz,temp,lux,lat,lon,speed,gpsFix,sound,fuelRaw,fuelPercent,mpuOK,lightOK
```

- The supplied record contains an exact, case-sensitive `DATA` prefix and 17 comma-delimited fields. Acceleration, gyroscope, temperature, lux, coordinates, speed and fuel percentage use finite decimal values. Conversion consumes the whole field in the C locale grammar, permits signs and exponents for decimals, and rejects whitespace and partial tokens. The ADC field uses unsigned decimal digits.
- Latitude and longitude use inclusive geographic degree bounds of ±90 and ±180. Fuel percentage is 0–100 inclusive. Supply the ADC maximum from the verified firmware contract. Optional inclusive limits cover acceleration, gyroscope, temperature, lux and speed. With no configured limits, those measurements require finite, representable values.
- The provisional flag encoding is literal ASCII `0` or `1` for GPS fix, sound, MPU and light. Confirm that encoding, numeric syntax, units, and the treatment of unavailable measurements before attaching the parser. Fixture ADC values and optional measurement bounds are synthetic.
- Supply a frame terminator and a size budget up to the 512-byte built-in capacity. An explicit LF option permits a preceding CR, which counts against the budget. A partial read stays pending. Call `finish()` only at a genuine stream boundary to reject a pending unterminated frame. An overflow yields one rejection and discards bytes through the next terminator or stream boundary.

The C++ parser owns one fixed buffer and returns a value only after validating every field. BLE validation has bounded per-payload work and no queue. The caller controls receive-loop byte budgets, queue depth, callback serialization and synchronization of accepted state across tasks.

## Minimum adapter changes

| Boundary | Integration hook |
| --- | --- |
| ESP32 BLE write callback | Map the existing characteristic UUID to a payload kind. Pass the complete bytes and length to `validate_ble_payload` before decode, state mutation, or haptic dispatch. Route unmapped IDs to the unsupported result. Use the existing command handlers for accepted inputs. |
| ESP32 UART receive handler | Confirm the actual framing and supply a `UartValidationConfig`. Feed each byte once to the receiver-owned `UartRecordValidator`. Publish the returned aggregate as one state update using the application's synchronization. Keep BLE writes separate from this vehicle-measurement path. |
| Android `Protocol.kt` | Keep the existing UUIDs and field layout. In `encodeStreet`, truncate at a valid UTF-8 code point boundary before invoking the validator. Validate navigation and test-buzz arguments in their typed form before byte narrowing so invalid integers cannot alias supported codes. Keep the existing fuel fault interpretation and telemetry trailing-byte compatibility. |
| Android `BleClusterLink.kt` | Gate `write` before diagnostic recording or enqueue. Gate `handleNotification` before decode, telemetry assignments or diagnostic recording. Update reconnect command caches only for accepted outgoing values. Use bounded reason codes and counters for rejections. Serialize access to counters with the callback owner. |

The validators store only reason counts for diagnostics. Each input rejection increments its reason once, saturating at 65,535. Configuration errors are reported separately. Adapters should emit bounded summaries using reason codes and counts, keeping payload bytes, text, location and credentials out of rejection output. [Pinned BleClusterLink.kt](https://github.com/roboticengguseratvit/motosync/blob/7c669ad10e2320a89c30153a9535c22bd26370d5/app/src/main/java/com/example/motosync/BleClusterLink.kt#L313)

On-device checks still need firmware revisions, BLE callback delivery and UUID coverage, UART framing and measurement domains, queue budgets, and verification of floating-point `std::from_chars` support in the target C++17 standard library. [Verification matrix](verification_matrix.md)
