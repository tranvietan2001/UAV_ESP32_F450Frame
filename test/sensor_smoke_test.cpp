#include <Arduino.h>
#include <unity.h>

#include "app/app_config.h"
#include "drivers/bme280_driver.h"
#include "drivers/bmi323_driver.h"
#include "drivers/qmc5883l_driver.h"
#include "hal/i2c_bus.h"

namespace {
hal::I2cBus bus(
    app::kI2cSdaPin,
    app::kI2cSclPin,
    app::kI2cClockHz);
}

void setUp() {}
void tearDown() {}

void test_i2c_initializes() {
    TEST_ASSERT_TRUE(bus.begin());
}

void test_bme280_is_detected() {
    drivers::Bme280Driver sensor(bus);
    TEST_ASSERT_TRUE(sensor.begin());
    TEST_ASSERT_EQUAL_UINT8(0x60, sensor.chipId());
}

void test_bmi323_is_detected() {
    drivers::Bmi323Driver sensor(bus);
    TEST_ASSERT_TRUE(sensor.begin());
    TEST_ASSERT_EQUAL_UINT8(0x43, sensor.chipId());
}

void test_qmc5883l_is_detected() {
    drivers::Qmc5883lDriver sensor(bus);
    TEST_ASSERT_TRUE(sensor.begin());
    TEST_ASSERT_EQUAL_UINT8(0xFF, sensor.chipId());
}

void setup() {
    delay(2000);
    UNITY_BEGIN();
    RUN_TEST(test_i2c_initializes);
    RUN_TEST(test_bme280_is_detected);
    RUN_TEST(test_bmi323_is_detected);
    RUN_TEST(test_qmc5883l_is_detected);
    UNITY_END();
}

void loop() {
    delay(1000);
}
