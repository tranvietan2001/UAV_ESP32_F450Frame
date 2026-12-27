#pragma once

#include <cstddef>
#include <stdint.h>

namespace hal {

class I2cBus {
public:
    I2cBus(uint8_t sda_pin, uint8_t scl_pin, uint32_t clock_hz);

    bool begin();
    bool probe(uint8_t address) const;
    bool write(uint8_t address, uint8_t register_address) const;
    bool write(uint8_t address, uint8_t register_address, uint8_t value) const;
    bool read(uint8_t address, uint8_t register_address, uint8_t *buffer, size_t length) const;

private:
    uint8_t sda_pin_;
    uint8_t scl_pin_;
    uint32_t clock_hz_;
};

}  // namespace hal
