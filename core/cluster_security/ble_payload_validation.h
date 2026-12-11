#ifndef MOTOSYNC_CORE_CLUSTER_SECURITY_BLE_PAYLOAD_VALIDATION_H
#define MOTOSYNC_CORE_CLUSTER_SECURITY_BLE_PAYLOAD_VALIDATION_H

#include <cstddef>
#include <cstdint>

namespace motosync {

// The adapter selects a kind from the existing characteristic. These values are local.
enum class BlePayloadKind {
    Navigation,
    Street,
    VibrationStrength,
    TestBuzz,
    Trip,
    Fuel,
    Battery,
};

enum class BlePayloadError {
    None,
    InvalidLength,
    InvalidEnum,
    OutOfRange,
    InvalidText,
    UnsupportedKind,
};

// Checks the audited Android payload shapes. Confirm firmware byte counts before
// connecting this check to live GATT callbacks. The caller supplies vehicle-specific
// bounds and handles the fuel fault sentinel before presenting range as current.
[[nodiscard]] BlePayloadError validate_ble_payload(BlePayloadKind kind, const std::uint8_t* data,
                                                   std::size_t size) noexcept;

} // namespace motosync

#endif
