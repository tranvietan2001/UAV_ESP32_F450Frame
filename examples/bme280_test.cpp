#include <Arduino.h>

#include "app/app_config.h"
#include "drivers/bme280_driver.h"
#include "hal/i2c_bus.h"

hal::I2cBus bus(app::kI2cSdaPin, app::kI2cSclPin, app::kI2cClockHz);
drivers::Bme280Driver sensor(bus);

void setup() {
    Serial.begin(115200);
    bus.begin();
    if (!sensor.begin()) {
        Serial.println("BME280: FAIL");
        return;
    }
    Serial.printf("BME280: OK, chip ID=0x%02X\n", sensor.chipId());
}

void loop() {
    drivers::Bme280Sample sample{};
    if (sensor.read(sample)) {
        Serial.printf(
            "T=%.2f C, P=%.2f Pa, H=%.2f %%\n",
            sample.temperature_c,
            sample.pressure_pa,
            sample.humidity_percent);
    } else {
        Serial.println("BME280 read failed");
    }
    delay(1000);
}
