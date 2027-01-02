#ifndef FC_BMP280_H
#define FC_BMP280_H

#include <Arduino.h>
#include <Wire.h>

struct BMP280Data {
  float temperatureC;
  float pressurePa;
};

class FC_BMP280 {
public:
  explicit FC_BMP280(TwoWire &wire = Wire);
  bool begin(uint8_t address);
  bool read(BMP280Data &data);

private:
  bool readRegisters(uint8_t reg, uint8_t *buffer, size_t length);
  bool writeRegister(uint8_t reg, uint8_t value);
  float readTemperature(int32_t rawTemperature);

  TwoWire *_wire;
  uint8_t _address;
  bool _initialized;
  uint16_t _digT1;
  int16_t _digT2;
  int16_t _digT3;
  uint16_t _digP1;
  int16_t _digP2;
  int16_t _digP3;
  int16_t _digP4;
  int16_t _digP5;
  int16_t _digP6;
  int16_t _digP7;
  int16_t _digP8;
  int16_t _digP9;
  int32_t _tFine;
};

#endif
