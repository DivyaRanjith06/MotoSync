# MotoSync requirements

These requirements describe planned behaviour. Conditional features depend on the Android interface. Numerical values and integration contracts remain open until confirmed. Keep IDs stable as wording changes, and reference the applicable IDs in tests and evidence. [Open decisions](open_decisions.md)

## Dashboard

| ID | Status | Requirement |
| --- | --- | --- |
| UI-001 | Planned | Display vehicle speed. |
| UI-002 | Planned | Display fuel level. |
| UI-003 | Planned | Display estimated remaining range when valid. |
| UI-004 | Planned | Display battery voltage. |
| UI-005 | Planned | Indicate the next navigation maneuver. |
| UI-006 | Planned | Display distance to the next maneuver. |
| UI-007 | Planned | Display navigation instruction or street text. |
| UI-008 | Planned | Indicate BLE connection status. |
| UI-009 | Planned | Indicate navigation availability. |
| UI-010 | Planned | Indicate a low-fuel warning. |
| UI-011 | Planned | Indicate a low-battery warning. |
| UI-012 | Planned | Indicate a fuel sensor fault. |
| UI-013 | Planned | Indicate a battery sensor fault. |
| UI-014 | Planned | Indicate stale and invalid data explicitly. |
| UI-015 | Planned | Display a six-digit passkey when an authorized pairing event supplies it. |
| UI-016 | Conditional | Display ETA if supported by the final Android interface. |
| UI-017 | Conditional | Display remaining trip distance if supported by the final Android interface. |

## Portable cluster logic

| ID | Status | Requirement |
| --- | --- | --- |
| CORE-001 | Planned | Apply fuel calibration using the confirmed sensor and tank model. |
| CORE-002 | Planned | Estimate remaining range when the required inputs are valid. |
| CORE-003 | Planned | Apply battery warning and recovery logic with hysteresis. |
| CORE-004 | Planned | Map ambient-light input to a brightness decision. |
| CORE-005 | Planned | Decide haptic direction and when to issue a trigger. |
| CORE-006 | Planned | Suppress duplicate haptic triggers. |
| CORE-007 | Planned | Track signal validity, freshness, and recovery using caller-supplied monotonic time. |

## Validation and fault handling

| ID | Status | Requirement |
| --- | --- | --- |
| SEC-001 | Planned | Reject inputs that fail schema validation. |
| SEC-002 | Planned | Validate numeric ranges and supported enum values. |
| SEC-003 | Planned | Validate and sanitize navigation text. |
| SEC-004 | Planned | Maintain invalid-message rejection counters. |
| SEC-005 | Planned | Handle navigation timeouts and BLE disconnects. |
| SEC-006 | Planned | Detect analog sensor faults using confirmed fault criteria. |
| SEC-007 | Planned | Prevent stale and invalid values from appearing as current readings. |
| SEC-008 | Planned | Keep trusted vehicle readings beyond the write authority of wireless navigation inputs. |
| SEC-009 | Planned | Record reproducible security and fault test evidence. |

## Implementation constraints

| ID | Status | Requirement |
| --- | --- | --- |
| ARCH-001 | Planned | Keep portable calculations, validation, and decisions independent of LVGL, SDL, ESP32 headers, and GPIO. |
| ARCH-002 | Planned | Put platform-specific code behind interfaces and keep hardware actuation in the hardware layer. |
| ARCH-003 | Planned | Use public LVGL APIs for the dashboard. |
| ARCH-004 | Planned | Confirm hardware thresholds, calibration, communication schemas, authentication contracts, and timing before firmware integration. Label mock values as simulation-only. |

C++17 for portable modules and RGB565 for firmware rendering are provisional design choices. The desktop baseline is recorded separately from feature requirements. [Architecture](../architecture/system_architecture.md) · [Desktop baseline](../test_evidence/simulator_baseline.md)
