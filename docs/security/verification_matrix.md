# Security verification matrix

Run the standalone host suite in Debug and Release from a C++17 developer shell. Use synthetic input, an injected monotonic clock and a fake actuator for independent development. Reserve BLE, UART, backup and motor stop evidence for authorized integration. Report redacted results tied to source revisions and configuration. [Run instructions](../../README.md#repository-and-host-tests)

| Test | Threat → requirement | Host or release check | Remaining integration evidence |
| --- | --- | --- | --- |
| VR-01 | R1 → VAL-001 | `ble_payload_validation_test` checks seven payload kinds, exact candidate lengths, enum and numeric bounds, malformed UTF-8 and the legacy fuel fault marker. | Compare captures or firmware encoders with expected lengths and verify no invalid packet updates real state. |
| VR-02 | R2 → VAL-002 | Feed valid, malformed, partial and overlong synthetic UART records. Assert resynchronization and no partial updates. | Inspect actual framing and accepted fields on both controllers. |
| VR-03 | R3 → VAL-003 | Exceed the approved queue and buffer budgets with synthetic load and assert bounded processing and recovery. | Confirm target memory and timing limits. |
| VR-04 | R1, R2, R3 → VAL-004 | Count one documented outcome per rejected event. Confirm redaction, counter overflow behaviour and bounded diagnostic output. | Confirm live adapter rejection counts and diagnostics. |
| VR-05 | R4 → FR-001 | `signal_test` checks default availability, timestamps and status predicate. Add fake-clock samples at, before and after each expiry. | Confirm approved expiry deadlines and real clock behaviour. |
| VR-06 | R4 → FR-002 | Compare current values and accepted timestamps after malformed, rejected and retired-connection events. | Exercise reconnect and late callbacks with the team adapter. |
| VR-07 | R4 → FR-003 | Trigger loss and expiry while the virtual actuator is pending or active. Check invalidation, cancellation requests and no retired output. | Measure actual motor stopping and cancellation on authorized hardware. |
| VR-08 | R5 → PRIV-001 | Run a redacted release scan against synthetic tracked files and packaged artifacts with planted credential patterns. | Apply the scanner to approved clean release outputs. |
| VR-09 | R5 → PRIV-002 | Check that release evidence records owner remediation and restrictions without exposing key values. | Owner confirms rotation or revocation and cloud restrictions. |
| VR-10 | R6 → PRIV-003 | Test synthetic migration, deletion, restart and storage failure. | Verify backup and transfer exclusions on an authorized Android environment. |
| VR-11 | R7 → PRIV-004 | Capture diagnostic output with synthetic sensitive markers and require bounded, redacted summaries. | Inspect Android debug and release diagnostic paths. |

## Rebaseline evidence

Fresh x64 MSVC/Ninja builds completed in Debug and Release. Both configurations passed `signal_test` and `ble_payload_validation_test` (2/2 each). The active targets use the C++ standard library and platform runtime.

The retained signal and BLE payload tests are host-side foundations. UART, freshness, Android privacy, and live hardware checks remain pending. Test fixtures synthesize payloads from the audited Android formats. They do not validate the unavailable firmware.
