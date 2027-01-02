#include <Arduino.h>
#include <Wire.h>

#include <FC_BMI323.h>
#include <FC_BMP280.h>
#include "config.h"

FC_BMI323 imu;
FC_BMP280 bmp;

bool initializeBmp280() {
  if (bmp.begin(BMP280_ADDRESS_ALT) || bmp.begin(BMP280_ADDRESS)) {
    Serial.println("BMP280 I2C init success!");
    return true;
  }

  Serial.println("BMP280 I2C init failed at 0x76 and 0x77.");
  return false;
}

void setup() {
  Serial.begin(115200);

  if (!Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN, I2C_FREQUENCY)) {
    Serial.println("I2C initialization failed.");
    while (true) {
      delay(1000);
    }
  }

  if (!imu.begin(BMI323_ADDRESS)) {
    Serial.println("BMI323 I2C init failed!");
    while (true) {
      delay(1000);
    }
  }
  Serial.println("BMI323 I2C init success!");

  if (!initializeBmp280()) {
    while (true) {
      delay(1000);
    }
  }

  Serial.println("Sensors configured");
}

void loop() {
  BMI323Data imuSample;
  BMP280Data bmpSample;

  Serial.println("---- Sensor Data ----");
  if (imu.read(imuSample)) {
    Serial.printf("Accel (g): X=%.3f Y=%.3f Z=%.3f\n", imuSample.accelXG,
                  imuSample.accelYG, imuSample.accelZG);
    Serial.printf("Gyro (dps): X=%.3f Y=%.3f Z=%.3f\n", imuSample.gyroXDps,
                  imuSample.gyroYDps, imuSample.gyroZDps);
    Serial.printf("BMI323 temperature = %.2f *C\n", imuSample.temperatureC);
  } else {
    Serial.println("BMI323 read failed");
  }

  if (bmp.read(bmpSample)) {
    Serial.printf("BMP280 temperature = %.2f *C\n", bmpSample.temperatureC);
    Serial.printf("Pressure = %.2f Pa\n", bmpSample.pressurePa);
    const float pressureHpa = bmpSample.pressurePa / 100.0f;
    const float altitude =
        44330.0f * (1.0f - powf(pressureHpa / 1013.25f, 0.1903f));
    Serial.printf("Approx altitude = %.2f m\n", altitude);
  } else {
    Serial.println("BMP280 read failed");
  }

  Serial.println();
  delay(200);
}
