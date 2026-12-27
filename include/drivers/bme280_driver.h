#pragma once

#include <stdint.h>

#include "hal/i2c_bus.h"

namespace drivers {

struct Bme280Sample {
    float temperature_c;
    float pressure_pa;
    float humidity_percent;
};

class Bme280Driver {
public:
    explicit Bme280Driver(hal::I2cBus &bus, uint8_t address = 0x76);

    bool begin();
    bool read(Bme280Sample &sample);
    uint8_t chipId() const;

private:
    struct Calibration {
        uint16_t dig_t1;
        int16_t dig_t2;
        int16_t dig_t3;
        uint16_t dig_p1;
        int16_t dig_p2;
        int16_t dig_p3;
        int16_t dig_p4;
        int16_t dig_p5;
        int16_t dig_p6;
        int16_t dig_p7;
        int16_t dig_p8;
        int16_t dig_p9;
        uint8_t dig_h1;
        int16_t dig_h2;
        uint8_t dig_h3;
        int16_t dig_h4;
        int16_t dig_h5;
        int8_t dig_h6;
    };

    hal::I2cBus &bus_;
    uint8_t address_;
    uint8_t chip_id_ = 0;
    int32_t t_fine_ = 0;
    Calibration calibration_{};

    bool readCalibration();
};

}  // namespace drivers
