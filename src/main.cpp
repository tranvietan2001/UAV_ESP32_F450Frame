// #include <Arduino.h>
// #include <Wire.h>
// #include "config.h"

// void setup() {
//   Serial.begin(115200);
//   delay(1000);

//   Serial.println("\nESP32-S3 I2C scanner");
//   if (!Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN, I2C_FREQUENCY)) {
//     Serial.println("ERROR: I2C initialization failed");
//     while (true) {
//       delay(1000);
//     }
//   }

//   Serial.printf("I2C started: SDA=%d, SCL=%d, clock=%lu Hz\n",
//                 I2C_SDA_PIN, I2C_SCL_PIN,
//                 static_cast<unsigned long>(I2C_FREQUENCY));
// }

// void loop() {
//   uint8_t devicesFound = 0;

//   Serial.println("\nScanning I2C addresses...");
//   for (uint8_t address = 0x08; address <= 0x77; ++address) {
//     Wire.beginTransmission(address);
//     const uint8_t error = Wire.endTransmission();

//     if (error == 0) {
//       Serial.printf("I2C device found at 0x%02X\n", address);
//       ++devicesFound;
//     } else if (error != 2) {
//       Serial.printf("I2C error %u at address 0x%02X\n", error, address);
//     }
//   }

//   if (devicesFound == 0) {
//     Serial.println("No I2C devices found; check wiring and power.");
//   }
//   delay(I2C_SCAN_INTERVAL_MS);
// }


#include <7Semi_BMI323.h>
#include <Adafruit_BMP280.h>
#include "config.h"

BMI323_7Semi imu;
Adafruit_BMP280 bmp;

void setup() {

  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

  Serial.begin(115200);

  /**
  * Initialize IMU using I2C
  */
  if (!imu.beginI2C(BMI323_ADDRESS)) {
    Serial.println("IMU I2C init failed!");
    while (1)
      ;
  } 
  else {
    Serial.println("IMU I2C init success!");
  }

    /**
  * Initialize BMP280 using I2C
  */

  bool status;
  status = bmp.begin(BMP280_ADDRESS_ALT, BMP280_CHIPID);


  if (!status) {
    Serial.println(F("Could not find a valid BMP280 sensor, check wiring or "
                      "try a different address!"));
    Serial.print("SensorID was: 0x"); Serial.println(bmp.sensorID(),16);
    Serial.print("        ID of 0xFF probably means a bad address, a BMP 180 or BMP 085\n");
    Serial.print("   ID of 0x56-0x58 represents a BMP 280,\n");
    Serial.print("        ID of 0x60 represents a BME 280.\n");
    Serial.print("        ID of 0x61 represents a BME 680.\n");
    while (1) delay(10);
}

  /* Default settings from datasheet. */
  bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,     /* Operating Mode. */
                  Adafruit_BMP280::SAMPLING_X2,     /* Temp. oversampling */
                  Adafruit_BMP280::SAMPLING_X16,    /* Pressure oversampling */
                  Adafruit_BMP280::FILTER_X16,      /* Filtering. */
                  Adafruit_BMP280::STANDBY_MS_500); /* Standby time. */

  /* Configure accelerometer */
  imu.setAccelConfig(
    BMI3_ACC_ODR_100HZ,
    BMI3_ACC_BW_ODR_QUARTER,
    BMI3_ACC_MODE_NORMAL,
    BMI3_ACC_RANGE_2G,
    BMI3_ACC_AVG1);

  /* Configure gyroscope */
  imu.setGyroConfig(
    BMI3_GYR_ODR_100HZ,
    BMI3_GYR_BW_ODR_QUARTER,
    BMI3_GYR_MODE_NORMAL,
    BMI3_GYR_RANGE_2000DPS,
    BMI3_GYR_AVG1);

  Serial.println("Sensor configured");
}

void loop() {
  float ax, ay, az;
  float gx, gy, gz;
  float temperature;
  uint32_t sensor_time;

  Serial.println("---- Sensor Data ----");

  /* Read accelerometer and gyroscope data */
  if (imu.readAccel(ax, ay, az)) {
    Serial.print("Accel (g): X=");
    Serial.print(ax, 3);
    Serial.print(" Y=");
    Serial.print(ay, 3);
    Serial.print(" Z=");
    Serial.println(az, 3);
  } else {
    Serial.println("Accel read failed");
  }

  if (imu.readGyro(gx, gy, gz)) {
    Serial.print("Gyro (dps): X=");
    Serial.print(gx, 3);
    Serial.print(" Y=");
    Serial.print(gy, 3);
    Serial.print(" Z=");
    Serial.println(gz, 3);
  } else {
    Serial.println("Gyro read failed");
  }

  Serial.print(F("Temperature = "));
  Serial.print(bmp.readTemperature());
  Serial.println(" *C");

  Serial.print(F("Pressure = "));
  Serial.print(bmp.readPressure());
  Serial.println(" Pa");

  Serial.print(F("Approx altitude = "));
  Serial.print(bmp.readAltitude(1013.25)); /* Adjusted to local forecast! */
  Serial.println(" m");



  Serial.println();
  delay(200);
}
