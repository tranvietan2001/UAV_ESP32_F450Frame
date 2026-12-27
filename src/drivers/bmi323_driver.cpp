#include "drivers/bmi323_driver.h"

#include <Arduino.h>

namespace drivers {

namespace {
constexpr uint8_t kChipIdReg = 0x00;
constexpr uint8_t kStatusReg = 0x02;
constexpr uint8_t kAccDataXReg = 0x03;
constexpr uint8_t kGyroDataXReg = 0x09;
constexpr uint8_t kAccConfReg = 0x20;
constexpr uint8_t kGyrConfReg = 0x21;
constexpr uint8_t kCommandReg = 0x7E;

int16_t signed16(const uint8_t *data) {
    return static_cast<int16_t>(
        static_cast<uint16_t>(data[0]) |
        (static_cast<uint16_t>(data[1]) << 8));
}
}  // namespace

Bmi323Driver::Bmi323Driver(hal::I2cBus &bus, uint8_t address)
    : bus_(bus), address_(address) {}

bool Bmi323Driver::begin() {
    uint8_t id = 0;
    if (!bus_.read(address_, kChipIdReg, &id, 1)) {
        return false;
    }
    chip_id_ = id;
    if (id != 0x43) {
        return false;
    }

    if (!bus_.write(address_, kCommandReg, 0xDE) &&
        !bus_.write(address_, kCommandReg, 0xDE)) {
        return false;
    }
    delay(10);

    // 6.25 Hz to 6.4 kHz; these values use +/-2 g and +/-125 dps ranges.
    if (!bus_.write(address_, kAccConfReg, 0x28) ||
        !bus_.write(address_, kGyrConfReg, 0x28)) {
        return false;
    }
    delay(2);
    return true;
}

uint8_t Bmi323Driver::chipId() const {
    return chip_id_;
}

bool Bmi323Driver::read(Bmi323Sample &sample) {
    uint8_t status = 0;
    if (!bus_.read(address_, kStatusReg, &status, 1)) {
        return false;
    }

    uint8_t acc[6];
    if (!bus_.read(address_, kAccDataXReg, acc, sizeof(acc))) {
        return false;
    }
    for (uint8_t i = 0; i < 3; ++i) {
        const int16_t raw = signed16(&acc[i * 2]);
        sample.acceleration_g[i] = static_cast<float>(raw) / 16384.0f;
    }

    uint8_t gyro[6];
    if (!bus_.read(address_, kGyroDataXReg, gyro, sizeof(gyro))) {
        return false;
    }
    for (uint8_t i = 0; i < 3; ++i) {
        const int16_t raw = signed16(&gyro[i * 2]);
        sample.angular_velocity_dps[i] = static_cast<float>(raw) / 262.0f;
    }
    return true;
}

}  // namespace drivers
