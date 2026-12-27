#include "drivers/bme280_driver.h"

#include <Arduino.h>

namespace drivers {

namespace {
constexpr uint8_t kChipIdReg = 0xD0;
constexpr uint8_t kResetReg = 0xE0;
constexpr uint8_t kControlHumidityReg = 0xF2;
constexpr uint8_t kStatusReg = 0xF3;
constexpr uint8_t kControlMeasurementReg = 0xF4;
constexpr uint8_t kConfigReg = 0xF5;
constexpr uint8_t kDataReg = 0xF7;

uint16_t littleEndian16(const uint8_t *data) {
    return static_cast<uint16_t>(data[0]) |
           (static_cast<uint16_t>(data[1]) << 8);
}

int16_t littleEndianSigned16(const uint8_t *data) {
    return static_cast<int16_t>(littleEndian16(data));
}
}  // namespace

Bme280Driver::Bme280Driver(hal::I2cBus &bus, uint8_t address)
    : bus_(bus), address_(address) {}

bool Bme280Driver::begin() {
    uint8_t id = 0;
    if (!bus_.read(address_, kChipIdReg, &id, 1)) {
        return false;
    }
    chip_id_ = id;
    if (id != 0x60) {
        return false;
    }
    if (!bus_.write(address_, kResetReg, 0xB6)) {
        return false;
    }
    delay(10);
    if (!readCalibration()) {
        return false;
    }
    if (!bus_.write(address_, kControlHumidityReg, 0x01) ||
        !bus_.write(address_, kControlMeasurementReg, 0x27) ||
        !bus_.write(address_, kConfigReg, 0xA0)) {
        return false;
    }
    return true;
}

uint8_t Bme280Driver::chipId() const {
    return chip_id_;
}

bool Bme280Driver::readCalibration() {
    uint8_t data[26];
    if (!bus_.read(address_, 0x88, data, sizeof(data))) {
        return false;
    }
    calibration_.dig_t1 = littleEndian16(&data[0]);
    calibration_.dig_t2 = littleEndianSigned16(&data[2]);
    calibration_.dig_t3 = littleEndianSigned16(&data[4]);
    calibration_.dig_p1 = littleEndian16(&data[6]);
    calibration_.dig_p2 = littleEndianSigned16(&data[8]);
    calibration_.dig_p3 = littleEndianSigned16(&data[10]);
    calibration_.dig_p4 = littleEndianSigned16(&data[12]);
    calibration_.dig_p5 = littleEndianSigned16(&data[14]);
    calibration_.dig_p6 = littleEndianSigned16(&data[16]);
    calibration_.dig_p7 = littleEndianSigned16(&data[18]);
    calibration_.dig_p8 = littleEndianSigned16(&data[20]);
    calibration_.dig_p9 = littleEndianSigned16(&data[22]);
    calibration_.dig_h1 = data[25];

    uint8_t humidity[7];
    if (!bus_.read(address_, 0xE1, humidity, sizeof(humidity))) {
        return false;
    }
    calibration_.dig_h2 = littleEndianSigned16(&humidity[0]);
    calibration_.dig_h3 = humidity[2];
    calibration_.dig_h4 = static_cast<int16_t>(
        (static_cast<uint16_t>(humidity[3]) << 4) |
        (humidity[4] & 0x0F));
    calibration_.dig_h5 = static_cast<int16_t>(
        (static_cast<uint16_t>(humidity[5]) << 4) |
        (humidity[4] >> 4));
    if ((calibration_.dig_h4 & 0x0800) != 0) {
        calibration_.dig_h4 |= static_cast<int16_t>(0xF000);
    }
    if ((calibration_.dig_h5 & 0x0800) != 0) {
        calibration_.dig_h5 |= static_cast<int16_t>(0xF000);
    }
    calibration_.dig_h6 = static_cast<int8_t>(humidity[6]);
    return true;
}

bool Bme280Driver::read(Bme280Sample &sample) {
    if (!bus_.write(address_, kControlMeasurementReg, 0x25)) {
        return false;
    }

    uint8_t data[8];
    if (!bus_.read(address_, kDataReg, data, sizeof(data))) {
        return false;
    }

    const int32_t adc_pressure =
        (static_cast<int32_t>(data[0]) << 12) |
        (static_cast<int32_t>(data[1]) << 4) |
        (static_cast<int32_t>(data[2]) >> 4);
    const int32_t adc_temperature =
        (static_cast<int32_t>(data[3]) << 12) |
        (static_cast<int32_t>(data[4]) << 4) |
        (static_cast<int32_t>(data[5]) >> 4);
    const int32_t adc_humidity =
        (static_cast<int32_t>(data[6]) << 8) |
        static_cast<int32_t>(data[7]);

    int32_t var1 = ((((adc_temperature >> 3) -
                      (static_cast<int32_t>(calibration_.dig_t1) << 1))) *
                    static_cast<int32_t>(calibration_.dig_t2)) >> 11;
    int32_t var2 =
        (((((adc_temperature >> 4) -
            static_cast<int32_t>(calibration_.dig_t1)) *
           ((adc_temperature >> 4) -
            static_cast<int32_t>(calibration_.dig_t1))) >> 12) *
         static_cast<int32_t>(calibration_.dig_t3)) >> 14;
    t_fine_ = var1 + var2;
    sample.temperature_c =
        static_cast<float>((t_fine_ * 5 + 128) >> 8) / 100.0f;

    int64_t pressure_var1 =
        static_cast<int64_t>(t_fine_) - 128000;
    int64_t pressure_var2 =
        pressure_var1 * pressure_var1 *
        static_cast<int64_t>(calibration_.dig_p6);
    pressure_var2 =
        pressure_var2 + ((pressure_var1 * static_cast<int64_t>(calibration_.dig_p5)) << 17);
    pressure_var2 =
        pressure_var2 + (static_cast<int64_t>(calibration_.dig_p4) << 35);
    pressure_var1 =
        ((pressure_var1 * pressure_var1 *
          static_cast<int64_t>(calibration_.dig_p3)) >> 8) +
        ((pressure_var1 * static_cast<int64_t>(calibration_.dig_p2)) << 12);
    pressure_var1 =
        ((static_cast<int64_t>(1) << 47) + pressure_var1) *
        static_cast<int64_t>(calibration_.dig_p1) >> 33;
    if (pressure_var1 == 0) {
        sample.pressure_pa = 0.0f;
    } else {
        int64_t pressure =
            1048576 - static_cast<int64_t>(adc_pressure);
        pressure =
            (pressure - (pressure_var2 >> 12)) * 3125;
        pressure = pressure / pressure_var1;
        pressure_var1 =
            (static_cast<int64_t>(calibration_.dig_p9) *
             (pressure >> 13) * (pressure >> 13)) >> 25;
        pressure_var2 =
            (static_cast<int64_t>(calibration_.dig_p8) * pressure) >> 19;
        pressure =
            ((pressure + pressure_var1 + pressure_var2) >> 8) +
            (static_cast<int64_t>(calibration_.dig_p7) << 4);
        sample.pressure_pa = static_cast<float>(pressure) / 256.0f;
    }

    int32_t humidity =
        t_fine_ - 76800;
    humidity =
        (((adc_humidity << 14) -
          (static_cast<int32_t>(calibration_.dig_h4) << 20) -
          (static_cast<int32_t>(calibration_.dig_h5) * humidity) +
          16384) >> 15);
    humidity =
        (humidity *
         (((((humidity * static_cast<int32_t>(calibration_.dig_h6)) >> 10) *
            (((humidity *
               static_cast<int32_t>(calibration_.dig_h3)) >> 11) +
             32768)) >> 10) +
          2097152) *
         static_cast<int32_t>(calibration_.dig_h2) +
         8192) >> 14;
    humidity =
        humidity - (((((humidity >> 15) * (humidity >> 15)) >> 7) *
                     static_cast<int32_t>(calibration_.dig_h1)) >> 4);
    humidity = (humidity < 0) ? 0 : humidity;
    humidity = (humidity > 419430400) ? 419430400 : humidity;
    sample.humidity_percent =
        static_cast<float>(humidity >> 12) / 1024.0f;
    return true;
}

}  // namespace drivers
