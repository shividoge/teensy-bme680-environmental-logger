# Teensy BME680 Environmental Logger

Standalone firmware I wrote in February 2025 for a Teensy 4.0 environmental logger. A BME680 on I2C measures temperature and humidity along with pressure and gas resistance. Every two seconds the Teensy prints a reading over serial and appends it to datalog.txt on an SPI SD card.

## How it works

- setup() starts the BME680 and the SD card. If either one fails, it prints an error and halts so the fault is obvious.
- On boot it writes a header with a TimeLib timestamp. An existing log gets a "new data entry" marker, so separate runs stay easy to tell apart.
- Sensor settings: 8x temperature oversampling, 2x humidity, 4x pressure, IIR filter size 3, and a 320 °C gas heater for 150 ms.
- loop() opens the file for each row, then flushes and closes it. A power cut loses at most the row in progress.

## Hardware

- Teensy 4.0
- Adafruit BME680 breakout (I2C, default address 0x77)
- SPI microSD module

## Libraries

Adafruit BME680 and Adafruit Unified Sensor, plus SD and TimeLib (both ship with Teensyduino).
