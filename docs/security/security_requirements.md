# Three-feature security requirements

These eleven requirements supersede the active scope of the prior register. Historical IDs remain available in Git history. Use synthetic values until actual endpoint formats, sensor domains, timeouts, resource budgets and stop bounds are confirmed. [Threat assessment](TARA.md)

| ID | Requirement and acceptance evidence | Prior coverage | Status |
| --- | --- | --- | --- |
| VAL-001 | Validate the existing BLE characteristic payload for length, enums, numeric limits and text. Known valid data keeps its wire representation. Invalid fixtures cause zero accepted-state changes or dispatches. | SEC-001–SEC-003 and SR-006 | Verified in C++ and Kotlin host tests. Application wiring, UUID dispatch and firmware lengths pending. |
| VAL-002 | Bound UART assembly and validate framing, field count, finite values and agreed domains before publishing vehicle data. Malformed or overlong records cause no measurement update, and parsing resumes at the next complete valid record. | SR-006, SR-009 and CR-002 | Host parser verified against the supplied record layout. Firmware contract pending. |
| VAL-003 | Bound parser storage, queues and per-event work. Tests at and beyond configured limits demonstrate bounded use and recovery without partial state changes. | SR-010 and CR-001 | Host parser limits and recovery verified. Live queue budgets and endpoint memory/timing pending. |
| VAL-004 | Report rejections as bounded reason codes and counters. Each tested rejection increments its defined counter once, with zero raw payload or confidential content in output. | SEC-004, SR-013 and SR-014 | Host reason codes and saturating counters verified. Live diagnostic wiring pending. |
| FR-001 | Use caller-supplied monotonic receive time and per-signal expiry for navigation and telemetry. State transitions at the agreed expiry boundary, including a valid timestamp of zero. | CORE-007 and SR-008 | Generic signal model tested; expiry pending. |
| FR-002 | Update accepted state and its timestamp only from accepted input on the current connection. Rejected and retired-connection events leave both unchanged. | SEC-007, SR-008 and CR-001 | Planned. |
| FR-003 | On loss or expiry, invalidate current state and request cancellation through the local haptic interface. A fake actuator records cancellation and ignores retired queued output. Device verification measures actual stop behaviour against the approved bound. | SEC-005, SR-007 and SR-008 | Planned. |
| PRIV-001 | Prevent publication of confidential cloud credentials. Artifact checks detect seeded secret patterns in tracked text and APK contents, report redacted findings and fail the release gate. | SR-015 | Exposure evidence retained; gate pending. |
| PRIV-002 | Record owner review of exposed credentials, rotation or revocation, and approved cloud restrictions before release. An unresolved owner decision leaves the release gate open. | SR-015 | Owner-dependent release requirement. |
| PRIV-003 | Keep one authoritative ride store and enforce retention, deletion, backup and transfer policy. Per-ride and all-history deletion persist after restart and migration. Test excluded data across preferences, files and temporary copies. | SR-016 | Planned. |
| PRIV-004 | Redact sensitive BLE diagnostics while keeping bounded outcome summaries. Synthetic street text, locations, raw payloads and fixture credentials are absent from captured output. | SR-013 and SR-014 | Planned. |

Authentication and replay protection remain outside these controls. Receiver-side expiry is measured from local acceptance of the input. [Residual risks](TARA.md#residual-risks) · [Verification matrix](verification_matrix.md)
