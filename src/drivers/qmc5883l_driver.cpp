#include "drivers/qmc5883l_driver.h"

namespace drivers {

namespace {
constexpr uint8_t kDataXLSBReg = 0x00;
constexpr uint8_t kStatusReg = 0x06;
constexpr uint8_t kControl1Reg = 0x09;
constexpr uint8_t kControl2Reg = 0x0A;
constexpr uint8_t kSetResetReg = 0x0B;
constexpr uint8_t kChipIdReg = 0x0D;

int16_t signed16(const uint8_t *data) {
    return static_cast<int16_t>(
        static_cast<uint16_t>(data[0]) |
        (static_cast<uint16_t>(data[1]) << 8));
}
}  // namespace

Qmc5883lDriver::Qmc5883lDriver(hal::I2cBus &bus, uint8_t address)
    : bus_(bus), address_(address) {}

bool Qmc5883lDriver::begin() {
    uint8_t id = 0;
    if (!bus_.read(address_, kChipIdReg, &id, 1)) {
        return false;
    }
    chip_id_ = id;
    if (id != 0xFF) {
        return false;
    }
    if (!bus_.write(address_, kSetResetReg, 0x01) ||
        !bus_.write(address_, kControl2Reg, 0x00) ||
        !bus_.write(address_, kControl1Reg, 0x1D)) {
        return false;
    }
    return true;
}

uint8_t Qmc5883lDriver::chipId() const {
    return chip_id_;
}

bool Qmc5883lDriver::read(Qmc5883lSample &sample) {
    uint8_t status = 0;
    if (!bus_.read(address_, kStatusReg, &status, 1)) {
        return false;
    }
    if ((status & 0x01) == 0) {
        return false;
    }

    uint8_t data[6];
    if (!bus_.read(address_, kDataXLSBReg, data, sizeof(data))) {
        return false;
    }
    sample.x_uT = static_cast<float>(signed16(&data[0])) / 300.0f;
    sample.y_uT = static_cast<float>(signed16(&data[2])) / 300.0f;
    sample.z_uT = static_cast<float>(signed16(&data[4])) / 300.0f;
    return true;
}

}  // namespace drivers
