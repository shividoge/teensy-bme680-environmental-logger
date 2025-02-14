#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME680.h>
#include <TimeLib.h>  // Include TimeLib for timestamp support

const char* deviceErrorMessage = "I2C device number error!";
const char* sdCardErrorMessage = "Card failed, or not present";
const char* sdCardInitMessage = "Card initialized.";
const char* exampleMessage = "BME680 test";

// Create an instance of the BME680 sensor
Adafruit_BME680 bme;

File dataFile;

void setup() {
  Serial.begin(115200);

  // Check if the BME680 sensor is connected
  if (!bme.begin()) {
    Serial.println(deviceErrorMessage);  // Print error message if sensor is not found
    while (1);  // Stop execution here if sensor is not found
  }

  // Initialize SD card
  if (!SD.begin()) {
    Serial.println(sdCardErrorMessage);  // Print error message if SD card fails to initialize
    while (1);  // Stop execution here if SD card initialization fails
  }

  Serial.println(sdCardInitMessage);  // Print success message if SD card initializes

  // Check if the file exists, if so, append new data
  if (SD.exists("datalog.txt")) {
    dataFile = SD.open("datalog.txt", FILE_WRITE);
    if (dataFile) {
      // Indicate new data entry with timestamp
      dataFile.println();
      dataFile.println("=========================================");
      dataFile.print("New data entry at: ");
      dataFile.println(now());  // Timestamp for current entry
      dataFile.println("=========================================");
      dataFile.flush();
      dataFile.close();
    } else {
      Serial.println("Error opening the file for appending");
    }
  } else {
    // If file does not exist, create it and add header
    dataFile = SD.open("datalog.txt", FILE_WRITE);
    if (dataFile) {
      // Initial header message
      dataFile.println("=========================================");
      dataFile.print("New data log started at: ");
      dataFile.println(now());
      dataFile.println("=========================================");
      dataFile.flush();
      dataFile.close();
    } else {
      Serial.println("Error opening the file for writing");
    }
  }

  // Start the sensor
  bme.setTemperatureOversampling(BME680_OS_8X);
  bme.setHumidityOversampling(BME680_OS_2X);
  bme.setPressureOversampling(BME680_OS_4X);
  bme.setIIRFilterSize(BME680_FILTER_SIZE_3);
  bme.setGasHeater(320, 150);  // Set gas heater for BME680

  Serial.println(exampleMessage);  // Print example message to indicate BME680 test

  delay(2000);  // Wait for sensor to stabilize
}

void loop() {
  // Wait until the sensor has finished a reading
  if (!bme.performReading()) {
    Serial.println("Failed to perform reading!");
    return;
  }

  // Output the sensor readings
  Serial.print("Temperature: ");
  Serial.print(bme.temperature);
  Serial.print(" °C, Humidity: ");
  Serial.print(bme.humidity);
  Serial.print(" %, Pressure: ");
  Serial.print(bme.pressure / 100.0);
  Serial.print(" hPa, Gas Resistance: ");
  Serial.println(bme.gas_resistance);

  // Append the sensor data to the SD card
  dataFile = SD.open("datalog.txt", FILE_WRITE);
  if (dataFile) {
    // Write the sensor data to the file
    dataFile.print("Temperature: ");
    dataFile.print(bme.temperature);
    dataFile.print(" °C, Humidity: ");
    dataFile.print(bme.humidity);
    dataFile.print(" %, Pressure: ");
    dataFile.print(bme.pressure / 100.0);
    dataFile.print(" hPa, Gas Resistance: ");
    dataFile.println(bme.gas_resistance);
    dataFile.flush();  // Write data to SD card
    dataFile.close();  // Close the file after writing
  } else {
    Serial.println("Error opening the file for appending");
  }

  delay(2000);  // Delay between readings
}
