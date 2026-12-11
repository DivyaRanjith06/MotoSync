#include "core/cluster_security/uart_record_validation.h"

#include <charconv>
#include <cmath>
#include <iterator>
#include <string_view>

namespace motosync {
namespace {

bool valid_range(const std::optional<NumericRange>& range) noexcept
{
    return !range || (std::isfinite(range->minimum) && std::isfinite(range->maximum) &&
                      range->minimum <= range->maximum);
}

bool within(double value, const std::optional<NumericRange>& range) noexcept
{
    return !range || (range->minimum <= value && value <= range->maximum);
}

ValidationError parse_decimal(std::string_view token, double& value) noexcept
{
    if (!token.empty() && token.front() == '+') {
        token.remove_prefix(1);
        if (!token.empty() && token.front() == '-') return ValidationError::InvalidNumber;
    }
    if (token.empty()) return ValidationError::InvalidNumber;
    const auto end = token.data() + token.size();
    const auto result = std::from_chars(token.data(), end, value, std::chars_format::general);
    if (result.ptr != end || result.ec == std::errc::invalid_argument) {
        return ValidationError::InvalidNumber;
    }
    if (result.ec == std::errc::result_out_of_range) return ValidationError::OutOfRange;
    return std::isfinite(value) ? ValidationError::None : ValidationError::InvalidNumber;
}

ValidationError parse_adc(std::string_view token, std::uint32_t& value, std::uint32_t maximum) noexcept
{
    if (token.empty()) return ValidationError::InvalidNumber;
    const auto end = token.data() + token.size();
    const auto result = std::from_chars(token.data(), end, value);
    if (result.ptr != end || result.ec == std::errc::invalid_argument) {
        return ValidationError::InvalidNumber;
    }
    return result.ec == std::errc::result_out_of_range || value > maximum
        ? ValidationError::OutOfRange : ValidationError::None;
}

bool parse_flag(std::string_view token, bool& value) noexcept
{
    if (token == "0" || token == "1") {
        value = token == "1";
        return true;
    }
    return false;
}

ValidationError parse_record(std::string_view line, const UartValidationConfig& config,
                             UartVehicleRecord& value) noexcept
{
    const auto prefix_end = line.find(',');
    if (line.substr(0, prefix_end) != "DATA") return ValidationError::InvalidPrefix;
    if (prefix_end == std::string_view::npos) return ValidationError::InvalidFieldCount;
    line.remove_prefix(prefix_end + 1);

    std::array<std::string_view, 17> fields;
    for (std::size_t i = 0; i < fields.size(); ++i) {
        const auto comma = line.find(',');
        const bool last = i == fields.size() - 1;
        if (last != (comma == std::string_view::npos)) return ValidationError::InvalidFieldCount;
        fields[i] = line.substr(0, comma);
        if (!last) line.remove_prefix(comma + 1);
    }

    double* const measurements[] = {
        &value.ax, &value.ay, &value.az, &value.gx, &value.gy, &value.gz,
        &value.temperature, &value.lux, &value.latitude, &value.longitude, &value.speed,
    };
    for (std::size_t i = 0; i < std::size(measurements); ++i) {
        const auto error = parse_decimal(fields[i], *measurements[i]);
        if (error != ValidationError::None) return error;
    }
    if (!within(value.ax, config.acceleration) || !within(value.ay, config.acceleration) ||
        !within(value.az, config.acceleration) || !within(value.gx, config.gyroscope) ||
        !within(value.gy, config.gyroscope) || !within(value.gz, config.gyroscope) ||
        !within(value.temperature, config.temperature) || !within(value.lux, config.lux) ||
        !within(value.speed, config.speed) || value.latitude < -90 || value.latitude > 90 ||
        value.longitude < -180 || value.longitude > 180) {
        return ValidationError::OutOfRange;
    }
    if (!parse_flag(fields[11], value.gps_fix) || !parse_flag(fields[12], value.sound) ||
        !parse_flag(fields[15], value.mpu_ok) || !parse_flag(fields[16], value.light_ok)) {
        return ValidationError::InvalidEnum;
    }
    const auto adc_error = parse_adc(fields[13], value.fuel_raw, config.fuel_adc_max);
    if (adc_error != ValidationError::None) return adc_error;
    const auto percent_error = parse_decimal(fields[14], value.fuel_percent);
    if (percent_error != ValidationError::None) return percent_error;
    return value.fuel_percent >= 0 && value.fuel_percent <= 100
        ? ValidationError::None : ValidationError::OutOfRange;
}

} // namespace

UartRecordValidator::UartRecordValidator(UartValidationConfig config) noexcept
    : config_(config),
      configured_(config.delimiter != '\0' &&
                  std::string_view("DATA,0123456789.+-eE").find(config.delimiter) == std::string_view::npos &&
                  (!config.allow_cr_before_lf || config.delimiter == '\n') &&
                  config.max_record_bytes > 0 && config.max_record_bytes <= config.buffer_capacity &&
                  valid_range(config.acceleration) && valid_range(config.gyroscope) &&
                  valid_range(config.temperature) && valid_range(config.lux) && valid_range(config.speed))
{
}

UartValidationResult UartRecordValidator::reject(ValidationError error) noexcept
{
    counters_.record(error);
    return {error, std::nullopt};
}

UartValidationResult UartRecordValidator::push(char byte) noexcept
{
    if (!configured_) return reject(ValidationError::InvalidConfiguration);
    if (discarding_) {
        if (byte == config_.delimiter) discarding_ = false;
        return {};
    }
    if (byte != config_.delimiter) {
        if (size_ == config_.max_record_bytes) {
            size_ = 0;
            discarding_ = true;
            return reject(ValidationError::OversizedRecord);
        }
        buffer_[size_++] = byte;
        return {};
    }

    std::string_view line(buffer_.data(), size_);
    size_ = 0;
    if (config_.allow_cr_before_lf && !line.empty() && line.back() == '\r') {
        line.remove_suffix(1);
    }
    UartVehicleRecord record{};
    const auto error = parse_record(line, config_, record);
    if (error != ValidationError::None) return reject(error);
    return {ValidationError::None, record};
}

UartValidationResult UartRecordValidator::finish() noexcept
{
    if (!configured_) return reject(ValidationError::InvalidConfiguration);
    const bool incomplete = size_ != 0;
    size_ = 0;
    discarding_ = false;
    return incomplete ? reject(ValidationError::IncompleteRecord) : UartValidationResult{};
}

} // namespace motosync
