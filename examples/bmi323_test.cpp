#include <Arduino.h>

#include "app/app_config.h"
#include "drivers/bmi323_driver.h"
#include "hal/i2c_bus.h"

hal::I2cBus bus(app::kI2cSdaPin, app::kI2cSclPin, app::kI2cClockHz);
drivers::Bmi323Driver sensor(bus);

void setup() {
    Serial.begin(115200);
    bus.begin();
    if (!sensor.begin()) {
        Serial.println("BMI323: FAIL");
        return;
    }
    Serial.printf("BMI323: OK, chip ID=0x%02X\n", sensor.chipId());
}

void loop() {
    drivers::Bmi323Sample sample{};
    if (sensor.read(sample)) {
        Serial.printf(
            "Acc=(%.2f, %.2f, %.2f) g, Gyro=(%.2f, %.2f, %.2f) dps\n",
            sample.acceleration_g[0],
            sample.acceleration_g[1],
            sample.acceleration_g[2],
            sample.angular_velocity_dps[0],
            sample.angular_velocity_dps[1],
            sample.angular_velocity_dps[2]);
    } else {
        Serial.println("BMI323 read failed");
    }
    delay(1000);
}
