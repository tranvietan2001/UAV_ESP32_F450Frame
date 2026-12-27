#include <Arduino.h>

#include "app/app_config.h"
#include "application/system_controller.h"
#include "hal/i2c_bus.h"

namespace {
hal::I2cBus i2c_bus(
    app::kI2cSdaPin,
    app::kI2cSclPin,
    app::kI2cClockHz);
application::SystemController system_controller(i2c_bus);
}  // namespace

void setup() {
    Serial.begin(115200);
    while (!Serial && millis() < 2000) {
        delay(10);
    }

    if (!system_controller.initialize()) {
        Serial.println("[System] I2C initialization failed");
        return;
    }

    Serial.println("[System] I2C initialized");
    system_controller.run();
}

void loop() {
    vTaskDelay(pdMS_TO_TICKS(1000));
}
