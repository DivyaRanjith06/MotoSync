# Security verification matrix

The checks below are proposed. SEC-02 established traceability and ran no device or security tests. Use synthetic records, a fake monotonic clock, a scripted in-memory transport, and controlled cloud or device environments. Use authorized equipment for later live checks. Associate results with source revisions, fixtures, preconditions, expected and observed outcomes, and unresolved evidence. Publish redacted summaries. [Requirements](security_requirements.md) · [Risk register](TARA.md)

The SEC-03 protocol plan maps its `PT` cases and cross-language wire fixtures to the existing `V` checks. Cloud, location privacy, sensor and optional history checks retain their separate scope. [Protocol test plan](protocol_test_plan.md)

## Boundary and session controls

| Test | Threat → requirement | Method and pass evidence | Prerequisite |
| --- | --- | --- | --- |
| V-001 | T-01 → SR-001 | Exercise enrollment transitions with a simulated peer registry. Record identity and authorization decisions and verify rejected attempts make no registry change. | Host now. Enrollment workflow approval for device test. |
| V-002 | T-01, T-03, T-12 → SR-002 | Drive connection, capability, identity and readiness transitions in a fake transport. Verify zero accepted state updates before readiness. Repeat against the agreed endpoint contract. | Host now. Firmware and authorized phone/ESP32 for live assurance. |
| V-003 | T-02, T-04 → SR-003 | With synthetic records, exercise integrity and authenticity outcomes. Confirm rejected messages cause zero navigation, vehicle or actuation changes. Check binding to channel, direction and session. | Host policy now. Mechanism and endpoint contract needed for conformance. |
| V-004 | T-03 → SR-004 | Use synthetic duplicate and expired-session fixtures across reconnect and reset. Compare acceptance counts and state snapshots. | Host now. Verify actual reset and session behaviour on both endpoints. |
| V-005 | T-04 → SR-005 | Table-test the command-by-role policy and inspect dispatch receipts. Verify denied and unknown commands never reach normal dispatch. | Host now with synthetic roles. Approved command policy for release. |
| V-006 | T-02, T-13 → SR-006 | Test each codec with approved valid and invalid boundary fixtures. Check exact byte lengths, text validity, enum and numeric handling, and unchanged state on rejection. | Host with audited legacy encodings now. Final ranges and versioned schemas for conformance. |
| V-007 | T-04, T-05 → SR-007 | Use an in-memory actuator to measure call count and cancellation time. Later measure strength, duration, rate limits, and stop behaviour on an authorized stationary bench. | Host logic now. Approved haptic bounds and hardware for physical evidence. |
| V-008 | T-05 → SR-008 | Advance a fake clock around expiry. Test loss and recovery and record status transitions for accepted, stale and rejected samples. Repeat the disconnect check on paired devices. | Host with synthetic deadlines now. Production deadlines and firmware integration for device evidence. |
| V-009 | T-02, T-04, T-11 → SR-009 | Assert unchanged vehicle state and provenance after each synthetic wireless command. Review firmware read and write paths once supplied. | Host model now. Firmware to verify the actual authority boundary. |
| V-010 | T-06, T-13 → SR-010 | Apply bounded synthetic load around accepted limits. Measure queue, buffer, diagnostic size and recovery. Capture RAM and timing on target with approved budgets. | Host now with synthetic budgets. Target budgets and firmware for device measurements. |
| V-011 | T-01, T-03, T-12 → SR-011 | Review credential flow and storage policy, scan artifacts with value suppression, and exercise rotation and revocation using mock credentials. Confirm revoked sessions and new attempts fail on authorized endpoints. | Host policy now. Provisioning, storage capabilities and revocation timing for integration. |
| V-012 | T-12 → SR-012 | Simulate negotiation failure and unavailable protection. Verify both legacy and secure command paths cause zero live effects until verified readiness. Check simulation-only isolation. | Host now. Both endpoints must pass before enabling live commands. |
| V-017 | T-10 → SR-017 | Check the send gate with a fake protection state. On authorized devices, collect security-state evidence for negotiated confidentiality and verify the gate on loss of protection. Use synthetic data only. | Host gate now. Firmware and authorized Android/ESP32 needed to verify the real link. |

## Diagnostics, cloud and privacy

| Test | Threat → requirement | Method and pass evidence | Prerequisite |
| --- | --- | --- | --- |
| V-013 | T-07, T-10 → SR-013 | Review bounded diagnostic output for error and success paths. Assert sensitive synthetic markers are absent and event labels remain usable. | Host. |
| V-014 | T-06, T-07 → SR-014 | Count expected rejections and overload outcomes. Exercise exact increments, reset and overflow behaviour. | Host. |
| V-015 | T-08 → SR-015 | Review owner remediation, API/application restriction evidence and release artifact scan results without exposing values. Confirm restrictive configuration in an approved cloud test environment. | Owner and Android work. No ESP32 required. |
| V-016 | T-09 → SR-016 | Use synthetic rides to verify data minimization, deletion and retention across all stores. Check backup and transfer exclusion on a controlled Android environment. | Android unit tests and a controlled phone or emulator. |
| V-018 | T-07 → SR-018 | If adopted, verify protected diagnostic history access and expiry across restarts and check redaction. | Optional. Requires agreed retention and access policy. |

## Robustness and sensor diagnostics

| Test | Threat or finding → requirement | Method and pass evidence | Prerequisite |
| --- | --- | --- | --- |
| V-019 | T-03, T-05, T-06 and SEC-01-09 → CR-001 | Script asynchronous callbacks, denied permissions, setup failures and queue pressure. Verify stale callbacks do not advance the active session. Check the merged Android manifest and supported-device paths. | Host now. Representative Android API versions for device validation. |
| V-020 | T-06, T-11, T-13 → CR-002 | Feed synthetic complete, incomplete and oversize frames to a simulated receiver and compare accepted message counts. Confirm real GATT properties, MTU limits and UART framing against firmware on authorized hardware. | Host now with known Android payloads. Firmware required for UART framing and hardware limits. |
| V-021 | T-11 → SD-001 | Check invalid, stale, fault and recovery fixtures independently from BLE authorization. Verify approved bands and fault transitions with sensor evidence. | Host with synthetic fixtures. Firmware and sensor checks remain pending. |
| V-022 | T-11 → SD-002 | Test source changes and simulated fallback flags in the host model, then confirm NEO-6M and fallback transitions through the actual UART and consumer. | Host now. GPS source metadata and firmware required for integration. |
