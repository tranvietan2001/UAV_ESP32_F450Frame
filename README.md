# UAV_ESP32_F450Frame

PlatformIO project for the ESP32-S3 DevKitC-1.

## Build

```powershell
pio run
```

## Serial test

```powershell
pio device monitor
```

The firmware reads a BMI323 IMU and a BMP280 barometer over the same I2C bus and prints accelerometer, gyroscope, temperature, pressure, and estimated altitude at 115200 baud. Sensor drivers are separated into the project-local `lib/FC_BMI323` and `lib/FC_BMP280` libraries; the bundled vendor libraries are not used by the application. I2C pins, frequency, and sensor addresses are defined in `include/config.h`. Connect both sensors to the shared SDA/SCL lines with a common ground and suitable pull-ups.
