#pragma once

#include <stdint.h>

#include "hal/i2c_bus.h"

namespace drivers {

struct Qmc5883lSample {
    float x_uT;
    float y_uT;
    float z_uT;
};

class Qmc5883lDriver {
public:
    explicit Qmc5883lDriver(hal::I2cBus &bus, uint8_t address = 0x0D);

    bool begin();
    bool read(Qmc5883lSample &sample);
    uint8_t chipId() const;

private:
    hal::I2cBus &bus_;
    uint8_t address_;
    uint8_t chip_id_ = 0;
};

}  // namespace drivers
