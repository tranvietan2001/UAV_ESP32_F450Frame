#include "tasks/sensor_task.h"

#include <Arduino.h>

#include "app/app_config.h"
#include "drivers/bme280_driver.h"
#include "drivers/bmi323_driver.h"
#include "drivers/qmc5883l_driver.h"

namespace tasks {

namespace {
void sensorTask(void *parameter) {
    hal::I2cBus &bus = *static_cast<hal::I2cBus *>(parameter);

    drivers::Bme280Driver bme280(bus);
    drivers::Bmi323Driver bmi323(bus);
    drivers::Qmc5883lDriver qmc5883l(bus);

    const bool bme280_ok = bme280.begin();
    const bool bmi323_ok = bmi323.begin();
    const bool qmc5883l_ok = qmc5883l.begin();

    Serial.printf(
        "[Sensor] BME280=%s(0x%02X), BMI323=%s(0x%02X), GY271/QMC5883L=%s(0x%02X)\n",
        bme280_ok ? "OK" : "FAIL",
        bme280.chipId(),
        bmi323_ok ? "OK" : "FAIL",
        bmi323.chipId(),
        qmc5883l_ok ? "OK" : "FAIL",
        qmc5883l.chipId());

    while (true) {
        if (bme280_ok) {
            drivers::Bme280Sample sample{};
            if (bme280.read(sample)) {
                Serial.printf(
                    "[BME280] T=%.2f C, P=%.2f Pa, H=%.2f %%\n",
                    sample.temperature_c,
                    sample.pressure_pa,
                    sample.humidity_percent);
            }
        }

        if (bmi323_ok) {
            drivers::Bmi323Sample sample{};
            if (bmi323.read(sample)) {
                Serial.printf(
                    "[BMI323] Acc=(%.2f, %.2f, %.2f) g, Gyro=(%.2f, %.2f, %.2f) dps\n",
                    sample.acceleration_g[0],
                    sample.acceleration_g[1],
                    sample.acceleration_g[2],
                    sample.angular_velocity_dps[0],
                    sample.angular_velocity_dps[1],
                    sample.angular_velocity_dps[2]);
            }
        }

        if (qmc5883l_ok) {
            drivers::Qmc5883lSample sample{};
            if (qmc5883l.read(sample)) {
                Serial.printf(
                    "[GY271/QMC5883L] B=(%.2f, %.2f, %.2f) uT\n",
                    sample.x_uT,
                    sample.y_uT,
                    sample.z_uT);
            }
        }

        vTaskDelay(pdMS_TO_TICKS(app::kSensorTaskPeriodMs));
    }
}
}  // namespace

void startSensorTask(hal::I2cBus &bus) {
    xTaskCreate(
        sensorTask,
        "sensor_task",
        app::kSensorTaskStackWords,
        &bus,
        app::kSensorTaskPriority,
        nullptr);
}

}  // namespace tasks
