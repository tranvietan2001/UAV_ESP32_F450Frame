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

The firmware scans for I2C devices every five seconds and prints results at 115200 baud. I2C pin, frequency, and scan-interval definitions are in `include/config.h`. Connect I2C devices with shared ground and appropriate pull-ups before expecting a device address to appear.
