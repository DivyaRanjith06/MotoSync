# MotoSync security project context

MotoSync is a supplementary motorcycle instrument prototype with an Android navigation app, Arduino firmware on ESP32 and ESP32-S3, and an Arduino_GFX dashboard. The active contribution covers legacy message validation, communication freshness and fail-safe handling, Android sensitive-data protection, and restricted BLE device access. [Security requirements](docs/security/security_requirements.md)

## Existing architecture and security hooks

| Boundary | Existing contract | Minimal security hook |
| --- | --- | --- |
| Android ↔ cluster BLE | Existing characteristics carry navigation, street, trip, vibration strength, test buzz, fuel and battery records. The audited Android source is pinned in SEC-01. | Gate protected GATT operations on the current authenticated, encrypted bond and the two-phone enrollment registry. Validate the payload before dispatch, track freshness, and keep diagnostics redacted. |
| Controller ↔ controller UART | Pinned firmware sends DATA and APP at 115200 baud, 8N1 and nominally 500 ms. APP also sends on changes. | Validate the two records and expire them independently. APP heartbeats convey bridge liveness and do not refresh BLE navigation at the source. |
| Vehicle state → display and haptics | The pinned ESP32 handles sensors, BLE and optional buzz outputs. The ESP32-S3 renders the 800 × 480 Arduino_GFX dashboard. | Apply the firmware patches to gate existing publication and cancellation hooks. Keep wireless input outside the write authority for vehicle measurements. |
| Android state → storage, diagnostics and releases | Ride history has two stores in the audited revision. The APK and diagnostics have documented exposure concerns. | Use one authoritative ride store, verify deletion and backup exclusions, redact BLE diagnostics, and gate artifact publication. |

The verified source layouts are `DATA,ax,ay,az,gx,gy,gz,temp,lux,lat,lon,speed,gpsFix,sound,fuelRaw,fuelPercent,mpuOK,lightOK` and `APP,ble,dir,dist,eta,remain,buzz,range,street`. Deployment expiry and cancellation deadlines still require device evidence. [Pinned firmware guide](docs/security/firmware_integration.md)

## Integration and branch preparation

The sole published team branch at inspection contains the Android application at `a5fc4f8061d8436d5c4453c756da773c848e2ba8`. Its tree contains no firmware or integrated application-and-firmware base. It is newer than the audited Android revision. Re-review affected functions against the eventual integration commit before editing team source. [Team tree inspected](https://github.com/roboticengguseratvit/motosync/tree/a5fc4f8061d8436d5c4453c756da773c848e2ba8)

The personal project and team repository have independent histories. When the integrated team revision is available, verify its exact SHA and create local `security-features` **from that team revision**. Use it as the source for a PR targeting the integrated team branch. With no direct write access, use a fork of the team repository and the same upstream base. Publication requires explicit approval.

Transfer the portable security sources and needed signal interface, their tests, relevant security documentation, and narrowly scoped Android and firmware integration diffs. Apply them as file-level changes on the team base, then list the reason for each existing source change. Keep the personal history, legacy tooling and archives outside the transfer. The team base remains pending, so the transfer plan is prepared without a branch from the Android-only tip.

Source-only packages, pinned Android patch instructions, and device acceptance checklists are described in the final verification report. [Transfer strategy](docs/security/security_verification.md#transfer-strategy)

## Integration inputs

Confirm the exact build profiles and Arduino/BLE backend for the pinned firmware, then measure live UART and BLE cadence, clock behaviour and physical haptic stopping. Final verification also needs the Android build and backup/transfer environment, and a product decision for legacy-only ride history. [Verification matrix](docs/security/verification_matrix.md)

F4 needs the exact Arduino BLE backend and version, a verified owner enrollment and management path, a way to authenticate pairing on both ends, and native bond restoration and removal evidence. Confirm current link status and stable bond identity across privacy addresses and reboot before enabling protected GATT operations. [Device access integration](docs/security/ble_device_access.md)
