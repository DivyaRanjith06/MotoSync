# MotoSync security contribution

MotoSync combines an Android navigation app, ESP32 vehicle firmware and an Arduino_GFX motorcycle display. This repository contains four host-verified security features for the existing communication paths.

| Feature | Host-verified implementation | Device work |
| --- | --- | --- |
| F1 Packet and command validation | C++ and Kotlin legacy BLE validation, bounded DATA and APP parsing, and redacted rejection counters | Build the pinned firmware patches and verify live framing, domains and callbacks |
| F2 Freshness and fail-safe handling | Independent navigation, Android telemetry, DATA and APP deadlines, connection retirement and cancellation requests | Confirm deadlines, timer behavior and physical haptic cancellation |
| F3 Android sensitive-data protection | Redacted release scanner, ride-history policy and metadata diagnostics | Build the app and verify upgrade, deletion, backup and transfer |
| F4 Restricted BLE device access | Owner-approved registry for two authenticated bonded phones | Verify native pairing, bond storage, protected GATT and revocation |

BLE UUIDs, payload layouts and UART formats are preserved. The firmware patches integrate F1/F2. The Android patch combines F1–F3. F4 remains blocked until native link evidence and exact-attempt owner commissioning are verified. The explicit legacy BLE bench option provides no enrolled-device access control. Application-layer replay protection and cryptographic message integrity remain residual risks. [Project context](PROJECT_CONTEXT.md) · [Threat assessment](docs/security/TARA.md)

## Integration packages

Run `python -B tools/package_security.py --out build/security-compatibility-delivery` to produce the two source ZIPs and their SHA-256 manifests. Each includes the pinned source patches, portable modules, tests and an acceptance checklist. The firmware package includes a two-sketch layout generator. [Firmware guide](docs/security/firmware_integration.md) · [Android guide](docs/security/android_integration.md)

## Repository and host tests

Portable firmware code lives in `core/`. Android-independent modules live in `kotlin/`. CMake, Kotlin/JVM and Python test entry points are in `tests/`. The final verification report records the test commands, decision-trace comparisons, desktop benchmark and transfer plan. [Final verification](docs/security/security_verification.md) · [Verification matrix](docs/security/verification_matrix.md)
