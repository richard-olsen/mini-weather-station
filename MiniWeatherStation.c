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

    float humidity = 0;
    float temperature = 0;
    readDHT20(&humidity, &temperature);
    
    while (true) {
        printf("Data:\n");
        printf("\tHumidity %f\n", humidity);
        printf("\tTemperature %f\n", temperature);
        sleep_ms(1000);
        readDHT20(&humidity, &temperature);
    }
}
