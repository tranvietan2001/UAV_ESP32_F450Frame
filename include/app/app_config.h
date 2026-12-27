#pragma once

#include <stdint.h>

namespace app {

constexpr uint8_t kI2cSdaPin = 21;
constexpr uint8_t kI2cSclPin = 22;
constexpr uint32_t kI2cClockHz = 400000;
constexpr uint32_t kSensorTaskPeriodMs = 1000;
constexpr uint32_t kSensorTaskStackWords = 4096;
constexpr uint8_t kSensorTaskPriority = 2;

}  // namespace app
