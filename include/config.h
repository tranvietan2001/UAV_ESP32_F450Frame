#ifndef CONFIG_H
#define CONFIG_H

#define I2C_SDA_PIN 21
#define I2C_SCL_PIN 20
#define I2C_FREQUENCY 100000UL
#define I2C_SCAN_INTERVAL_MS 5000UL


#define BMP280_ADDRESS      (0x77) /**< The default I2C address for the sensor. */
#define BMP280_ADDRESS_ALT  (0x76) /**< Alternative I2C address for the sensor. */
#define BMP280_CHIPID       (0x58) /**< Default chip ID. */

#define BMI323_ADDRESS      (0x68) /**< The default I2C address for the sensor. */


#endif
