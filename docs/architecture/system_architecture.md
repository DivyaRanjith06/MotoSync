# MotoSync system architecture

## Current desktop baseline

The simulator initializes LVGL, creates a desktop display and input devices through its HAL, and runs the widgets demo. The verified Windows build uses SDL2. It reports an 800 × 480 LVGL display in RGB565 with 2 bytes per pixel. [Baseline evidence](../test_evidence/simulator_baseline.md)

## Target hardware

| Component | Target |
| --- | --- |
| Main controller | ESP32 DevKit V1 |
| Display controller | ESP32-S3 DevKitC-1, N16R8 variant |
| Panel | 5-inch SmartElex capacitive-touch TFT, 800 × 480, 24-bit parallel RGB |
| Firmware rendering format | RGB565, provisional pending hardware confirmation |
| Touch | I2C |
| Inter-controller link | UART |
| Smartphone link | BLE |
| Vehicle inputs | Fuel level, battery voltage, ambient light, and a speed source to be finalized |
| Directional feedback | Left and right vibration motors controlled through the hardware layer |

The panel's 24-bit RGB interface describes the panel link. Firmware framebuffer format, conversion, and byte order remain hardware integration decisions. [Open decisions](../requirements/open_decisions.md)

## Planned module boundaries

| Path | Responsibility |
| --- | --- |
| `core/interfaces/` | Hardware-independent input, output, and timing contracts |
| `core/cluster_logic/` | Calculations, warnings, freshness, recovery, brightness, and haptic decisions |
| `core/cluster_security/` | Schema, range, enum and text validation, rejection counters, and fault-handling rules |
| `dashboard/screens/`, `dashboard/widgets/` | LVGL views driven by validated cluster state |
| `dashboard/assets/`, `dashboard/theme/` | Dashboard assets and visual styling |
| `simulator/mock_hal/`, `simulator/mock_ble/` | Simulation-only vehicle samples, connection events, and navigation messages |
| `tests/unit/`, `tests/integration/`, `tests/security/` | Portable logic tests, simulator integration tests, and validation and fault tests |

## Planned data flow and authority

1. Hardware or mock adapters supply vehicle samples. BLE or its simulator mock supplies navigation and connection events through a separate input interface.
2. Validation classifies input quality. The portable core uses caller-supplied monotonic time to evaluate freshness and recovery and produces dashboard state and haptic decisions.
3. The dashboard uses public LVGL APIs to render that state, including invalid and stale indications and passkeys from authorized pairing events. A hardware adapter owns physical actuation.

Wireless navigation input has authority over navigation state only. Vehicle readings stay under their vehicle input interface. Keep validation, calculations, and decisions independent of LVGL, SDL, ESP32 headers, and GPIO. Use C++17 provisionally for the portable core. [Requirements](../requirements/requirements.md)
