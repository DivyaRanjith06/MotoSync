# Residual risks and integration gates

These risks remain possible even if the proposed controls pass. Each needs an owner and an explicit disposition before live use. No residual risk has been accepted in SEC-02. This assessment supplies prototype engineering evidence. Automotive cybersecurity certification is outside its scope. [TARA](TARA.md)

| Residual risk | What remains after treatment | Evidence or decision needed |
| --- | --- | --- |
| RR-01 Physical access | Access to wiring, debug ports, firmware or storage can bypass assumptions made at the wireless boundary. Separation of vehicle signals limits accidental or wireless write authority but cannot establish physical tamper resistance. | Review UART and debug access, credential storage, and provisioning on both boards. Agree the physical threat scope and whether device hardening is required. T-11. |
| RR-02 Compromised authorized phone | A trusted phone can issue requests within its granted authority. Authentication cannot establish the rider's current intent. Receiver limits and revocation reduce the possible effect. | Agree enrollment recovery, revocation timing and haptic command policy. Verify limits on authorized hardware. T-03, T-04. |
| RR-03 GPS measurement trust | Authenticated transport can preserve provenance but cannot establish the true speed or location. GNSS errors, sensor faults and simulated fallback can produce misleading input if provenance is lost. | Confirm source and validity flags, fallback indication and recovery on both controller paths. T-05, T-11. |
| RR-04 Radio interference | BLE may be delayed or unavailable. Expiry and cancellation limit old-data effects; they cannot guarantee communication availability. | Agree availability expectations and verify safe degradation and recovery in an authorized lab. T-05, T-06. |
| RR-05 Credential copies and privacy | Retired APKs may remain distributed. Location history outside MotoSync-controlled stores may persist after deletion. | Owner verifies rotation, usage and restrictions. Android owner confirms backup, transfer, deletion and retention boundaries. T-08, T-09, T-10. |
| RR-06 Integration mismatch | A host receiver can pass synthetic tests while the actual endpoints differ in security settings, framing, timing or supported states. | Compare both firmware revisions and Android build configuration against the agreed contract. Record actual device evidence before enabling live commands. T-01, T-07, T-12, T-13. |

## Mandatory gates

- **Host work can proceed now.** Use the pinned Android encodings, a simulated ESP32 receiver, a scripted transport, caller-supplied monotonic time, and simulation-only values. Keep vehicle data on its own interface.
- **Before live commands or trusted BLE telemetry.** Confirm BLE termination, stack and security capabilities, enrollment and revocation, permitted messages, confidentiality and integrity, freshness and replay handling, safe haptic limits, resource budgets, and fail-closed behaviour. Verify both endpoints with the approved [verification matrix](verification_matrix.md).
- **Before release or artifact publication.** Obtain owner disposition of the SEC-01 credential exposure. Verify release artifact scanning, restricted credentials, and location data minimization, retention and backup handling.

## Controls that can be deferred

Persistent protected diagnostics under SR-018 can wait until operational incident review needs them. Reassess hardware-backed key storage, tamper resistance, and additional UART link protection after the physical-access scope and actual firmware protections are known. A deferral does not waive credential protection, source separation, strict validation, bounded processing, or the live-command gates.
