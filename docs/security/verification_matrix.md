# Security verification matrix

Run the standalone host suite in Debug and Release from a C++17 developer shell. Use synthetic input, an injected monotonic clock and a fake actuator for independent development. Reserve BLE, UART, backup and motor stop evidence for authorized integration. Report redacted results tied to source revisions and configuration. [Run instructions](../../README.md#repository-and-host-tests)

| Test | Threat → requirement | Host or release check | Remaining integration evidence |
| --- | --- | --- | --- |
| VR-01 | R1 → VAL-001 | C++ and Kotlin tests pass shared approved-format fixtures and compare decisions on deterministic inputs. Tests cover both telemetry length policies, unknown kinds, malformed UTF-8 and fuel fault. Fake receivers preserve accepted navigation on rejection. | Verify UUID mapping, firmware lengths and live state gating. |
| VR-02 | R2 → VAL-002 | C++ tests pass valid, malformed, partial and overlong synthetic UART records with recovery and no partial updates. | Verify actual framing, encoding, domains and accepted fields on both controllers. |
| VR-03 | R3 → VAL-003 | Tests exercise exact and exceeded UART buffer limits and demonstrate recovery. BLE work is limited to the known payload fields and at most 20 street bytes. | Verify live queue budgets, receive-loop limits, target memory and timing. |
| VR-04 | R1, R2, R3 → VAL-004 | Host tests verify redacted reason counts, one increment per rejection and saturation at 65,535. Validators produce no raw diagnostic output. | Verify live diagnostic summaries and adapter rejection counts. |
| VR-05 | R4 → FR-001 | `signal_test` checks default availability, timestamps and status predicate. Add fake-clock samples at, before and after each expiry. | Confirm approved expiry deadlines and real clock behaviour. |
| VR-06 | R4 → FR-002 | Compare current values and accepted timestamps after malformed, rejected and retired-connection events. | Exercise reconnect and late callbacks with the team adapter. |
| VR-07 | R4 → FR-003 | Trigger loss and expiry while the virtual actuator is pending or active. Check invalidation, cancellation requests and no retired output. | Measure actual motor stopping and cancellation on authorized hardware. |
| VR-08 | R5 → PRIV-001 | Run a redacted release scan against synthetic tracked files and packaged artifacts with planted credential patterns. | Apply the scanner to approved clean release outputs. |
| VR-09 | R5 → PRIV-002 | Check that release evidence records owner remediation and restrictions without exposing key values. | Owner confirms rotation or revocation and cloud restrictions. |
| VR-10 | R6 → PRIV-003 | Test synthetic migration, deletion, restart and storage failure. | Verify backup and transfer exclusions on an authorized Android environment. |
| VR-11 | R7 → PRIV-004 | Capture diagnostic output with synthetic sensitive markers and require bounded, redacted summaries. | Inspect Android debug and release diagnostic paths. |

## F1 host evidence

Fresh x64 MSVC/Ninja builds completed in Debug and Release. Both passed `signal_test`, `ble_payload_validation_test` and `uart_record_validation_test` (3/3 each). Kotlin 2.2.10 with Temurin JDK 17 passed the standalone tests.

- Both C++ configurations and Kotlin agreed on all 74 shared fixtures and 2,048 generated BLE payloads. Each rejected 1,845 of the generated payloads. Additional checks exercised state gating and counter saturation.
- Each C++ UART run passed 59 named checks, plus 512 deterministic malformed records and 512 following recovery records. Additional repeated input drove rejection counters to saturation.

BLE fixtures are synthetic examples of the audited Android formats. UART fixtures use the supplied layout and synthetic integration settings. ESP32 and Android adapter checks, freshness, and Android privacy remain pending. [Packet validation and integration](packet_validation.md)
