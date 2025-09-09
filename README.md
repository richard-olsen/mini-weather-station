# Mini Weather Station
A little weather station that, when finished, will be able to report the temperature, humidity, and pressure.

## About
This project was designed to run off of a Raspberry Pi Pico 2 W and uses DHT20 and MPL3115A2. The DHT20 is used to measure relative humidity and temperature. The MPL3115A2 is used to measure pressure. The MPL3115A2 also provides readings for temperature, but is only being used as a barometer. These modules are connected to the Raspberry Pi and use the I2C protocol for communication. 

The project requires the Raspberry Pi Pico SDK. Raspberry Pi provides a cool vscode extension that generates project files and sets up the SDK.

## Module Datasheets
- [DHT20](https://cdn-shop.adafruit.com/product-files/5183/5193_DHT20.pdf)
- [MPL3115A2](https://cdn-shop.adafruit.com/datasheets/1893_datasheet.pdf)
