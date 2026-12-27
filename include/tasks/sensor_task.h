#pragma once

#include "hal/i2c_bus.h"

namespace tasks {

void startSensorTask(hal::I2cBus &bus);

}  // namespace tasks
