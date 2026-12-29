#include <Arduino.h>
#include <Wire.h>
#include "config.h"

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\nESP32-S3 I2C scanner");
  if (!Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN, I2C_FREQUENCY)) {
    Serial.println("ERROR: I2C initialization failed");
    while (true) {
      delay(1000);
    }
  }

  Serial.printf("I2C started: SDA=%d, SCL=%d, clock=%lu Hz\n",
                I2C_SDA_PIN, I2C_SCL_PIN,
                static_cast<unsigned long>(I2C_FREQUENCY));
}

void loop() {
  uint8_t devicesFound = 0;

  Serial.println("\nScanning I2C addresses...");
  for (uint8_t address = 0x08; address <= 0x77; ++address) {
    Wire.beginTransmission(address);
    const uint8_t error = Wire.endTransmission();

    if (error == 0) {
      Serial.printf("I2C device found at 0x%02X\n", address);
      ++devicesFound;
    } else if (error != 2) {
      Serial.printf("I2C error %u at address 0x%02X\n", error, address);
    }
  }

  if (devicesFound == 0) {
    Serial.println("No I2C devices found; check wiring and power.");
  }
  delay(I2C_SCAN_INTERVAL_MS);
}