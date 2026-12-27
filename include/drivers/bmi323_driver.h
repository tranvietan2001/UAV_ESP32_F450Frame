#pragma once

#include <stdint.h>

#include "hal/i2c_bus.h"

namespace drivers {

struct Bmi323Sample {
    float acceleration_g[3];
    float angular_velocity_dps[3];
};

class Bmi323Driver {
public:
    explicit Bmi323Driver(hal::I2cBus &bus, uint8_t address = 0x68);

    bool begin();
    bool read(Bmi323Sample &sample);
    uint8_t chipId() const;

private:
    hal::I2cBus &bus_;
    uint8_t address_;
    uint8_t chip_id_ = 0;
};

}  // namespace drivers
