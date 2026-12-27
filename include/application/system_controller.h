#pragma once

#include "hal/i2c_bus.h"

namespace application {

class SystemController {
public:
    explicit SystemController(hal::I2cBus &bus);

    bool initialize();
    void run();

private:
    hal::I2cBus &bus_;
};

}  // namespace application
