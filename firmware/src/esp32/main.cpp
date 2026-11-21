#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <Adafruit_NeoPixel.h>
#include <WiFi.h>
#include <Adafruit_BME680.h>
#include <Adafruit_LSM6DSOX.h>
#include "../../include/protocol.h"

#define MEGA_RX 5
#define MEGA_TX 4
#define I2C_SCL 6
#define I2C_SDA 7
#define IMU_CS 15
#define IMU_SCK 18
#define IMU_MOSI 17
#define IMU_MISO 16
#define FLASH_CS 10
#define FLASH_SCK 13
#define FLASH_MOSI 11
#define FLASH_MISO 12
#define SD_CS 9
#define SD_DET 8
#define NPX_PIN 39
#define NPX_COUNT 8

#define BME680_ADDR 0x76

#define I2C_FREQ 400000
#define SENSOR_POLL_MS 1000

Adafruit_NeoPixel npx(NPX_COUNT, NPX_PIN, NEO_GRB + NEO_KHZ800);
Adafruit_BME680 bme;
Adafruit_LSM6DSOX imu;

static bool loggingEnabled = false;
static uint32_t lastSensorRead = 0;
static SensorData lastSensorData = {0};
static bool bmeOk = false;
static bool imuOk = false;

static bool readFlashJedec(uint8_t* jedec)
{
    SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
    digitalWrite(FLASH_CS, LOW);
    SPI.transfer(0x9F);
    for (int i = 0; i < 3; i++)
        jedec[i] = SPI.transfer(0x00);
    digitalWrite(FLASH_CS, HIGH);
    SPI.endTransaction();
    return jedec[0] == 0xEF && jedec[1] == 0x40 && (jedec[2] == 0x18 || jedec[2] == 0x19);
}

static void updateSensors()
{
    uint32_t now = millis();
    if (now - lastSensorRead < SENSOR_POLL_MS && lastSensorData.valid)
        return;
    lastSensorRead = now;
    
    lastSensorData.valid = 0;
    
    if (bmeOk && bme.performReading())
    {
        lastSensorData.temperature = bme.temperature;
        lastSensorData.humidity = bme.humidity;
        lastSensorData.pressure = bme.pressure / 100.0;
        lastSensorData.gas_resistance = bme.gas_resistance;
        lastSensorData.valid |= 0x04;
    }
    
    if (imuOk)
    {
        sensors_event_t accel, gyro, temp;
        if (imu.getEvent(&accel, &gyro, &temp))
        {
            lastSensorData.gyro_x = (int16_t)(gyro.gyro.x * 1000);
            lastSensorData.gyro_y = (int16_t)(gyro.gyro.y * 1000);
            lastSensorData.gyro_z = (int16_t)(gyro.gyro.z * 1000);
            lastSensorData.valid |= 0x02;
        }
    }
    
    lastSensorData.timestamp = now / 1000;
}

static void sendSensorData()
{
    updateSensors();
    Serial1.write(RESP_SENSORS);
    Serial1.write((uint8_t*)&lastSensorData, sizeof(SensorData));
    uint8_t checksum = 0;
    uint8_t* p = (uint8_t*)&lastSensorData;
    for (size_t i = 0; i < sizeof(SensorData); i++)
        checksum ^= p[i];
    Serial1.write(checksum);
}

static void handleCommand()
{
    if (Serial1.available() == 0) return;
    
    uint8_t cmd = Serial1.read();
    
    switch (cmd)
    {
        case CMD_PING:
            Serial1.write(RESP_PING);
            break;
        case CMD_GET_SENSORS:
            sendSensorData();
            break;
        case CMD_GET_STATUS:
            Serial1.write(RESP_STATUS);
            Serial1.write(loggingEnabled ? 1 : 0);
            Serial1.write(WiFi.status());
            break;
        case CMD_START_LOGGING:
            loggingEnabled = true;
            Serial1.write(RESP_LOGGING);
            Serial1.write(1);
            break;
        case CMD_STOP_LOGGING:
            loggingEnabled = false;
            Serial1.write(RESP_LOGGING);
            Serial1.write(0);
            break;
        default:
            Serial1.write(RESP_NAK);
            break;
    }
}

void setup()
{
    Serial.begin(115200);
    Serial1.begin(115200, SERIAL_8N1, MEGA_RX, MEGA_TX);
    Wire.begin(I2C_SDA, I2C_SCL);
    Wire.setClock(I2C_FREQ);
    SPI.begin(FLASH_SCK, FLASH_MISO, FLASH_MOSI, FLASH_CS);

    pinMode(FLASH_CS, OUTPUT);
    digitalWrite(FLASH_CS, HIGH);
    pinMode(SD_CS, OUTPUT);
    digitalWrite(SD_CS, HIGH);
    pinMode(SD_DET, INPUT_PULLUP);

    npx.begin();
    npx.show();
    
    bmeOk = bme.begin(BME680_ADDR);
    if (bmeOk)
    {
        bme.setTemperatureOversampling(BME680_OS_8X);
        bme.setHumidityOversampling(BME680_OS_2X);
        bme.setPressureOversampling(BME680_OS_4X);
        bme.setIIRFilterSize(BME680_FILTER_SIZE_3);
        bme.setGasHeater(320, 150);
    }
    
    imuOk = imu.begin_I2C(0x6A, &Wire);
    if (!imuOk)
        imuOk = imu.begin_I2C(0x6B, &Wire);
    
    Serial.println("Mega2560+ ESP32 co-processor ready (protocol mode)");
}

void loop()
{
    /*
    uint32_t now = millis();
    
    handleCommand();
    
    while (Serial.available())
        Serial1.write(Serial.read());
    
    updateSensors();
    
    uint16_t hue = (now >> 2) % 360;
    for (int i = 0; i < NPX_COUNT; i++) {
        npx.setPixelColor(i, npx.ColorHSV(hue + i * 45));
        npx.show();
    }
        */

    for (uint16_t h = 0; h < 65535; h += 1500) {
        for (int i = 0; i < NPX_COUNT; i++) {
            npx.setPixelColor(i, npx.ColorHSV(h, 255, 255));
            npx.show();
        }
        delay(10);
    }
}
