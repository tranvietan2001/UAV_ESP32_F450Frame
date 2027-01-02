#include "FC_BMI323.h"

namespace {
constexpr uint8_t BMI323_CHIP_ID_REG = 0x00;
constexpr uint8_t BMI323_ACCEL_DATA_REG = 0x03;
constexpr uint8_t BMI323_TEMPERATURE_DATA_REG = 0x09;
constexpr uint8_t BMI323_ACCEL_CONFIG_REG = 0x20;
constexpr uint8_t BMI323_GYRO_CONFIG_REG = 0x21;
constexpr uint8_t BMI323_COMMAND_REG = 0x7E;
constexpr uint16_t BMI323_CHIP_ID = 0x0043;
constexpr size_t BMI323_I2C_DUMMY_BYTES = 2;
constexpr uint16_t BMI323_SOFT_RESET = 0xDEAF;
constexpr uint16_t BMI323_NORMAL_100HZ_2G_CONFIG = 0x4088;
constexpr uint16_t BMI323_NORMAL_100HZ_2000DPS_CONFIG = 0x40C8;

uint16_t readLittleEndian16(const uint8_t *data) {
  return static_cast<uint16_t>(data[0]) |
         (static_cast<uint16_t>(data[1]) << 8);
}

int16_t readSignedLittleEndian16(const uint8_t *data) {
  return static_cast<int16_t>(readLittleEndian16(data));
}
}  // namespace

FC_BMI323::FC_BMI323(TwoWire &wire)
    : _wire(&wire), _address(0), _initialized(false) {}

bool FC_BMI323::begin(uint8_t address) {
  _initialized = false;
  _address = address;

  uint8_t chipIdData[2];
  if (!readRegisters(BMI323_CHIP_ID_REG, chipIdData, sizeof(chipIdData)) ||
      chipIdData[0] != BMI323_CHIP_ID) {
    return false;
  }

  if (!writeRegister(BMI323_COMMAND_REG, BMI323_SOFT_RESET)) {
    return false;
  }
  delay(50);

  if (!readRegisters(BMI323_CHIP_ID_REG, chipIdData, sizeof(chipIdData)) ||
      chipIdData[0] != BMI323_CHIP_ID ||
      !writeRegister(BMI323_ACCEL_CONFIG_REG,
                     BMI323_NORMAL_100HZ_2G_CONFIG) ||
      !writeRegister(BMI323_GYRO_CONFIG_REG,
                     BMI323_NORMAL_100HZ_2000DPS_CONFIG)) {
    return false;
  }

  _initialized = true;
  return true;
}

bool FC_BMI323::read(BMI323Data &data) {
  if (!_initialized) {
    return false;
  }

  uint8_t motionData[12];
  uint8_t temperatureData[2];
  if (!readRegisters(BMI323_ACCEL_DATA_REG, motionData, sizeof(motionData)) ||
      !readRegisters(BMI323_TEMPERATURE_DATA_REG, temperatureData,
                     sizeof(temperatureData))) {
    return false;
  }

  data.accelXG = readSignedLittleEndian16(&motionData[0]) / 16384.0f;
  data.accelYG = readSignedLittleEndian16(&motionData[2]) / 16384.0f;
  data.accelZG = readSignedLittleEndian16(&motionData[4]) / 16384.0f;
  data.gyroXDps = readSignedLittleEndian16(&motionData[6]) / 16.4f;
  data.gyroYDps = readSignedLittleEndian16(&motionData[8]) / 16.4f;
  data.gyroZDps = readSignedLittleEndian16(&motionData[10]) / 16.4f;
  data.temperatureC =
      readSignedLittleEndian16(temperatureData) / 512.0f + 23.0f;
  return true;
}

bool FC_BMI323::readRegisters(uint8_t reg, uint8_t *buffer, size_t length) {
  _wire->beginTransmission(_address);
  _wire->write(reg);
  if (_wire->endTransmission(false) != 0) {
    return false;
  }

  const size_t wireLength = length + BMI323_I2C_DUMMY_BYTES;
  const size_t received = _wire->requestFrom(_address, wireLength);
  if (received != wireLength) {
    while (_wire->available()) {
      _wire->read();
    }
    return false;
  }

  for (size_t i = 0; i < BMI323_I2C_DUMMY_BYTES; ++i) {
    if (!_wire->available()) {
      return false;
    }
    _wire->read();
  }

  for (size_t i = 0; i < length; ++i) {
    if (!_wire->available()) {
      return false;
    }
    buffer[i] = static_cast<uint8_t>(_wire->read());
  }
  return true;
}

bool FC_BMI323::writeRegister(uint8_t reg, uint16_t value) {
  _wire->beginTransmission(_address);
  _wire->write(reg);
  _wire->write(static_cast<uint8_t>(value & 0xFF));
  _wire->write(static_cast<uint8_t>(value >> 8));
  return _wire->endTransmission() == 0;
}
