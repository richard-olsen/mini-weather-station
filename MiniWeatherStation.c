#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"

// I2C defines
// This example will use I2C0 on GPIO8 (SDA) and GPIO9 (SCL) running at 400KHz.
// Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments
#define I2C_PORT i2c0
#define I2C_SDA 8
#define I2C_SCL 9

#define DHT20_ADDRESS 0x38
#define MPL_ADDRESS 0x60

static uint8_t cmdTriggerMeasurment[] = { 0xAC, 0x33, 0x00 };

void readDHT20(float *humidity, float *temperature)
{
    if (i2c_write_blocking(I2C_PORT, DHT20_ADDRESS, cmdTriggerMeasurment, sizeof(cmdTriggerMeasurment), false) < 0)
    {
        return;
    }

    sleep_ms(80); // Wait for command to execute, DHT20 spec sheet says at least 80ms

    uint8_t data[7];
    if (i2c_read_blocking(I2C_PORT, DHT20_ADDRESS, data, 7, false) < 0)
    {
        return;
    }

    uint32_t srh = (data[1] << 12) | (data[2] << 4) | (data[3] >> 4);
    uint32_t st = ((data[3] & 0x0F) << 16) | (data[4] << 8) | data[5];
    *humidity = ((float)srh / (float)(1 << 20)) * 100.0f;
    *temperature = ((float)st / (float)(1 << 20)) * 200.0f - 50.0f;
}

float readBarometer()
{
    uint8_t reg = 0;
    uint8_t sensorData[7];
    i2c_write_blocking(I2C_PORT, MPL_ADDRESS, &reg, 1, true);
    i2c_read_blocking(I2C_PORT, MPL_ADDRESS, sensorData, sizeof(sensorData), false);
    
    uint32_t pressure = ((uint32_t)sensorData[3] & 0xF0) |
                        ((uint32_t)sensorData[2] << 8) |
                        ((uint32_t)sensorData[1] << 16);
    
    return ((pressure >> 4) / 4.0f);
}

int main()
{
    stdio_init_all();

    // I2C Initialisation. Using it at 400Khz.
    i2c_init(I2C_PORT, 400*1000);
    
    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);
    // For more examples of I2C use see https://github.com/raspberrypi/pico-examples/tree/master/i2c

    //float humidity = 0;
    //float temperature = 0;
    //readDHT20(&humidity, &temperature);
    uint8_t data;
    uint8_t reg = 0x26;
    i2c_write_blocking(I2C_PORT, MPL_ADDRESS, &reg, 1, true);
    i2c_read_blocking(I2C_PORT, MPL_ADDRESS, &data, 1, false);
    uint8_t cmd[] = { 0x26, 0x1 | (0x7 << 3) }; // This should enable the device to periodically take measurements
    i2c_write_blocking(I2C_PORT, MPL_ADDRESS, cmd, 2, false);

    sleep_ms(1000); // Wait for sensor to record data

    float humidity, temperature, pressure;

    while (true) {
        // printf("Data:\n");
        // float pascals = readBarometer();
        // float temperature = 0.0f;
        // float humidity = 0.0f;
        // readDHT20(&humidity, &temperature);
        // printf("\tPressure: %.2f Pa\n", pascals);
        // printf("\tPressure: %.2f mmHg\n", pascals * 0.0075);
        // printf("\tPressure: %.2f inHg\n", pascals * 0.000295);
        // printf("\tTemperature: %.2f C\n", temperature);
        // printf("\tHumidity: %.2f RH\n", humidity);
        readDHT20(&humidity, &temperature);
        pressure = readBarometer();

        int c = getchar_timeout_us(900000);

        if (c != PICO_ERROR_TIMEOUT)
        {
            if (c == 'A')
            {
                printf("H %f\nT %f\nP %f\n", humidity, temperature, pressure);
            }
        }
        sleep_ms(100);
    }
}
