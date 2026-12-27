#include "application/system_controller.h"

#include "tasks/sensor_task.h"

namespace application {

SystemController::SystemController(hal::I2cBus &bus)
    : bus_(bus) {}

bool SystemController::initialize() {
    if (!bus_.begin()) {
        return false;
    }
    return true;
}

void SystemController::run() {
    tasks::startSensorTask(bus_);
}

}  // namespace application
