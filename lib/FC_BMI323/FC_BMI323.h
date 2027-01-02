#ifndef FC_BMI323_H
#define FC_BMI323_H

#include <Arduino.h>
#include <Wire.h>

struct BMI323Data {
  float accelXG;
  float accelYG;
  float accelZG;
  float gyroXDps;
  float gyroYDps;
  float gyroZDps;
  float temperatureC;
};

class FC_BMI323 {
public:
  explicit FC_BMI323(TwoWire &wire = Wire);
  bool begin(uint8_t address);
  bool read(BMI323Data &data);

private:
  bool readRegisters(uint8_t reg, uint8_t *buffer, size_t length);
  bool writeRegister(uint8_t reg, uint16_t value);

  TwoWire *_wire;
  uint8_t _address;
  bool _initialized;
};

#endif
