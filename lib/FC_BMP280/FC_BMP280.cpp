#include "FC_BMP280.h"

namespace {
constexpr uint8_t BMP280_CHIP_ID_REG = 0xD0;
constexpr uint8_t BMP280_CALIB_REG = 0x88;
constexpr uint8_t BMP280_PRESSURE_DATA_REG = 0xF7;
constexpr uint8_t BMP280_CONFIG_REG = 0xF5;
constexpr uint8_t BMP280_CTRL_MEAS_REG = 0xF4;
constexpr uint8_t BMP280_CHIP_ID = 0x58;

uint16_t readLittleEndian16(const uint8_t *data) {
  return static_cast<uint16_t>(data[0]) |
         (static_cast<uint16_t>(data[1]) << 8);
}

int16_t readSignedLittleEndian16(const uint8_t *data) {
  return static_cast<int16_t>(readLittleEndian16(data));
}
}  // namespace

FC_BMP280::FC_BMP280(TwoWire &wire)
    : _wire(&wire),
      _address(0),
      _initialized(false),
      _digT1(0),
      _digT2(0),
      _digT3(0),
      _digP1(0),
      _digP2(0),
      _digP3(0),
      _digP4(0),
      _digP5(0),
      _digP6(0),
      _digP7(0),
      _digP8(0),
      _digP9(0),
      _tFine(0) {}

bool FC_BMP280::begin(uint8_t address) {
  _initialized = false;
  _address = address;

  uint8_t chipId = 0;
  if (!readRegisters(BMP280_CHIP_ID_REG, &chipId, 1) ||
      chipId != BMP280_CHIP_ID) {
    return false;
  }

  uint8_t calibration[24];
  if (!readRegisters(BMP280_CALIB_REG, calibration, sizeof(calibration))) {
    return false;
  }

  _digT1 = readLittleEndian16(&calibration[0]);
  _digT2 = readSignedLittleEndian16(&calibration[2]);
  _digT3 = readSignedLittleEndian16(&calibration[4]);
  _digP1 = readLittleEndian16(&calibration[6]);
  _digP2 = readSignedLittleEndian16(&calibration[8]);
  _digP3 = readSignedLittleEndian16(&calibration[10]);
  _digP4 = readSignedLittleEndian16(&calibration[12]);
  _digP5 = readSignedLittleEndian16(&calibration[14]);
  _digP6 = readSignedLittleEndian16(&calibration[16]);
  _digP7 = readSignedLittleEndian16(&calibration[18]);
  _digP8 = readSignedLittleEndian16(&calibration[20]);
  _digP9 = readSignedLittleEndian16(&calibration[22]);

  if (_digP1 == 0 ||
      !writeRegister(BMP280_CONFIG_REG, 0x90) ||
      !writeRegister(BMP280_CTRL_MEAS_REG, 0x57)) {
    return false;
  }

  delay(100);
  _initialized = true;
  return true;
}

bool FC_BMP280::read(BMP280Data &data) {
  if (!_initialized) {
    return false;
  }

  uint8_t rawData[6];
  if (!readRegisters(BMP280_PRESSURE_DATA_REG, rawData, sizeof(rawData))) {
    return false;
  }

  const int32_t rawPressure =
      (static_cast<int32_t>(rawData[0]) << 12) |
      (static_cast<int32_t>(rawData[1]) << 4) | (rawData[2] >> 4);
  const int32_t rawTemperature =
      (static_cast<int32_t>(rawData[3]) << 12) |
      (static_cast<int32_t>(rawData[4]) << 4) | (rawData[5] >> 4);

  const float temperatureC = readTemperature(rawTemperature);

  int64_t var1 = static_cast<int64_t>(_tFine) - 128000;
  int64_t var2 = var1 * var1 * _digP6;
  var2 += (var1 * _digP5) << 17;
  var2 += static_cast<int64_t>(_digP4) << 35;
  var1 = ((var1 * var1 * _digP3) >> 8) + ((var1 * _digP2) << 12);
  var1 = (((static_cast<int64_t>(1) << 47) + var1) * _digP1) >> 33;
  if (var1 == 0) {
    return false;
  }

  int64_t pressure = 1048576 - rawPressure;
  pressure = (((pressure << 31) - var2) * 3125) / var1;
  var1 = (static_cast<int64_t>(_digP9) * (pressure >> 13) *
          (pressure >> 13)) >>
         25;
  var2 = (static_cast<int64_t>(_digP8) * pressure) >> 19;
  pressure = ((pressure + var1 + var2) >> 8) +
             (static_cast<int64_t>(_digP7) << 4);

  data.temperatureC = temperatureC;
  data.pressurePa = static_cast<float>(pressure) / 256.0f;
  return true;
}

float FC_BMP280::readTemperature(int32_t rawTemperature) {
  const int64_t var1 =
      (((static_cast<int64_t>(rawTemperature >> 3) -
         (static_cast<int64_t>(_digT1) << 1)) *
        _digT2) >>
       11);
  const int64_t delta =
      static_cast<int64_t>(rawTemperature >> 4) - _digT1;
  const int64_t var2 = (((delta * delta) >> 12) * _digT3) >> 14;
  _tFine = static_cast<int32_t>(var1 + var2);
  return static_cast<float>((_tFine * 5 + 128) >> 8) / 100.0f;
}

bool FC_BMP280::readRegisters(uint8_t reg, uint8_t *buffer, size_t length) {
  _wire->beginTransmission(_address);
  _wire->write(reg);
  if (_wire->endTransmission(false) != 0) {
    return false;
  }

  const size_t received = _wire->requestFrom(_address, length);
  if (received != length) {
    while (_wire->available()) {
      _wire->read();
    }
    return false;
  }

  for (size_t i = 0; i < length; ++i) {
    if (!_wire->available()) {
      return false;
    }
    buffer[i] = static_cast<uint8_t>(_wire->read());
  }
  return true;
}

bool FC_BMP280::writeRegister(uint8_t reg, uint8_t value) {
  _wire->beginTransmission(_address);
  _wire->write(reg);
  _wire->write(value);
  return _wire->endTransmission() == 0;
}
