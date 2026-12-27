#include "hal/i2c_bus.h"

#include <Arduino.h>
#include <Wire.h>

namespace hal {

I2cBus::I2cBus(uint8_t sda_pin, uint8_t scl_pin, uint32_t clock_hz)
    : sda_pin_(sda_pin), scl_pin_(scl_pin), clock_hz_(clock_hz) {}

bool I2cBus::begin() {
    return Wire.begin(sda_pin_, scl_pin_, clock_hz_);
}

bool I2cBus::probe(uint8_t address) const {
    Wire.beginTransmission(address);
    return Wire.endTransmission() == 0;
}

bool I2cBus::write(uint8_t address, uint8_t register_address) const {
    Wire.beginTransmission(address);
    Wire.write(register_address);
    return Wire.endTransmission() == 0;
}

bool I2cBus::write(uint8_t address, uint8_t register_address, uint8_t value) const {
    Wire.beginTransmission(address);
    Wire.write(register_address);
    Wire.write(value);
    return Wire.endTransmission() == 0;
}

bool I2cBus::read(uint8_t address,
                  uint8_t register_address,
                  uint8_t *buffer,
                  size_t length) const {
    if (buffer == nullptr || length == 0) {
        return false;
    }

    Wire.beginTransmission(address);
    Wire.write(register_address);
    if (Wire.endTransmission(false) != 0) {
        return false;
    }

    if (Wire.requestFrom(static_cast<int>(address), static_cast<int>(length)) !=
        static_cast<int>(length)) {
        return false;
    }

    for (size_t i = 0; i < length; ++i) {
        buffer[i] = Wire.read();
    }
    return true;
}

}  // namespace hal
