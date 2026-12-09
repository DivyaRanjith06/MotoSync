# MotoSync project context

## Purpose and scope

MotoSync is an educational prototype for a supplementary motorcycle instrument cluster. It aims to keep navigation cues and vehicle information available on a dedicated display, with directional haptic feedback. The OEM speedometer remains the vehicle's primary instrument.

## Workstreams

| Workstream | Responsibilities |
| --- | --- |
| Hardware | ESP32 and ESP32-S3 firmware integration, sensors, display bring-up, calibration, physical wiring, UART communication, and hardware-facing interfaces |
| Android | Android navigation application, BLE communication, navigation messages, and connection management |
| Cluster software | Hardware-independent dashboard UI, calculations, validation, security-related logic, PC simulation, mock inputs, and automated verification |

The team still needs to confirm end-to-end security integration ownership and responsibility for firmware integration handoffs.

## Development state

- The **verified** desktop baseline builds and starts at 800 × 480 in RGB565 with 2 bytes per pixel. Rendering and mouse input were also checked in the widgets demo.
- **Planned** work includes the portable cluster and security logic, LVGL dashboard, mock HAL and BLE inputs, and automated tests.
- **Provisional** choices are C++17 for portable core modules and RGB565 for firmware rendering, subject to hardware confirmation.
- **Open** decisions include firmware versions, data contracts, calibration, timing, authentication, and ownership.

[Architecture](docs/architecture/system_architecture.md) · [Requirements](docs/requirements/requirements.md) · [Open decisions](docs/requirements/open_decisions.md) · [Baseline evidence](docs/test_evidence/simulator_baseline.md)

## Public and local information

Keep committed documentation suitable for the public repository. Store credentials, provisioning secrets, personal contact information, private team discussions, proprietary material, machine-specific paths, and unredacted logs in local or access-controlled storage.
