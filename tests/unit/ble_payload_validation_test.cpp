#include "core/cluster_security/ble_payload_validation.h"

#include <cstdlib>
#include <initializer_list>
#include <iostream>

namespace {

using motosync::BlePayloadError;
using motosync::BlePayloadKind;
using motosync::validate_ble_payload;

bool passed = true;

void expect(BlePayloadKind kind, std::initializer_list<std::uint8_t> bytes,
            BlePayloadError expected, const char* description)
{
    if (validate_ble_payload(kind, bytes.begin(), bytes.size()) != expected) {
        passed = false;
        std::cerr << "FAIL: " << description << '\n';
    }
}

} // namespace

int main()
{
    using Kind = BlePayloadKind;
    using Error = BlePayloadError;

    expect(Kind::Navigation, {1, 200, 0}, Error::None, "left in 200 m");
    expect(Kind::Navigation, {255, 0, 0}, Error::None, "navigation off");
    expect(Kind::Navigation, {6, 0, 0}, Error::InvalidEnum, "unknown direction");
    expect(Kind::Navigation, {1, 0}, Error::InvalidLength, "short navigation");
    expect(Kind::Navigation, {1, 0, 0, 0}, Error::InvalidLength, "long navigation");

    expect(Kind::Street, {}, Error::None, "empty street");
    expect(Kind::Street, {0xc3, 0xa9, 0xf0, 0x9f, 0x9a, 0xa6}, Error::None, "multibyte street");
    expect(Kind::Street, {0xc3}, Error::InvalidText, "truncated UTF-8");
    expect(Kind::Street, {0}, Error::InvalidText, "NUL control");
    expect(Kind::Street, {0x7f}, Error::InvalidText, "DEL control");
    expect(Kind::Street, {0xe0, 0x80, 0x80}, Error::InvalidText, "overlong UTF-8");
    expect(Kind::Street, {0xed, 0xa0, 0x80}, Error::InvalidText, "surrogate");
    expect(Kind::Street, {0xf4, 0x90, 0x80, 0x80}, Error::InvalidText, "out-of-range code point");
    const std::uint8_t street[21] = {
        'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A',
        'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A',
    };
    if (validate_ble_payload(Kind::Street, street, 20) != Error::None ||
        validate_ble_payload(Kind::Street, street, 21) != Error::InvalidLength ||
        validate_ble_payload(Kind::Street, nullptr, 1) != Error::InvalidLength) {
        passed = false;
        std::cerr << "FAIL: street buffer bounds\n";
    }

    expect(Kind::VibrationStrength, {100}, Error::None, "maximum strength");
    expect(Kind::VibrationStrength, {101}, Error::OutOfRange, "overbound strength");
    expect(Kind::TestBuzz, {3}, Error::None, "U-turn test buzz");
    expect(Kind::TestBuzz, {0}, Error::InvalidEnum, "unknown buzz code");
    expect(Kind::Trip, {0, 0, 255, 255, 255, 127}, Error::None, "maximum Android trip distance");
    expect(Kind::Trip, {0, 0, 0, 0, 0, 128}, Error::OutOfRange, "overbound trip distance");
    expect(Kind::Trip, {0, 0, 0, 0, 0}, Error::InvalidLength, "short trip");

    expect(Kind::Fuel, {60, 42, 0}, Error::None, "fuel and range");
    expect(Kind::Fuel, {255, 42, 0}, Error::None, "legacy fault plus retained range bytes");
    expect(Kind::Fuel, {101, 0, 0}, Error::OutOfRange, "invalid fuel percentage");
    expect(Kind::Fuel, {60, 42, 0, 0}, Error::InvalidLength, "long fuel");
    expect(Kind::Battery, {120, 0}, Error::None, "battery wire shape");
    expect(Kind::Battery, {120}, Error::InvalidLength, "short battery");
    expect(static_cast<Kind>(255), {}, Error::UnsupportedKind, "unknown local kind");
    return passed ? EXIT_SUCCESS : EXIT_FAILURE;
}
