#include <Arduino.h>

#include "app/app_config.h"
#include "drivers/qmc5883l_driver.h"
#include "hal/i2c_bus.h"

hal::I2cBus bus(app::kI2cSdaPin, app::kI2cSclPin, app::kI2cClockHz);
drivers::Qmc5883lDriver sensor(bus);

void setup() {
    Serial.begin(115200);
    bus.begin();
    if (!sensor.begin()) {
        Serial.println("GY271/QMC5883L: FAIL");
        return;
    }
    Serial.printf("GY271/QMC5883L: OK, chip ID=0x%02X\n", sensor.chipId());
}

void loop() {
    drivers::Qmc5883lSample sample{};
    if (sensor.read(sample)) {
        Serial.printf(
            "B=(%.2f, %.2f, %.2f) uT\n",
            sample.x_uT,
            sample.y_uT,
            sample.z_uT);
    } else {
        Serial.println("Waiting for GY271/QMC5883L data");
    }
    delay(1000);
}
