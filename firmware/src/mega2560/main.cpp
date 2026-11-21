#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include "../../include/protocol.h"

#define FRAM_ADDR 0x50
#define FRAM_SIZE 8192
#define ESP_SERIAL Serial3
#define SD_CS 53

static void framWrite(uint16_t addr, const uint8_t* data, size_t len)
{
    Wire.beginTransmission(FRAM_ADDR);
    Wire.write((uint8_t)(addr >> 8));
    Wire.write((uint8_t)(addr & 0xFF));
    Wire.write(data, len);
    Wire.endTransmission();
}

static void framRead(uint16_t addr, uint8_t* data, size_t len)
{
    Wire.beginTransmission(FRAM_ADDR);
    Wire.write((uint8_t)(addr >> 8));
    Wire.write((uint8_t)(addr & 0xFF));
    Wire.endTransmission(false);
    Wire.requestFrom((uint8_t)FRAM_ADDR, (uint8_t)len);
    for (size_t i = 0; i < len && Wire.available(); i++)
        data[i] = Wire.read();
}

static void logToFRAM(SensorData* data)
{
    static uint16_t logIndex = 0;
    uint16_t addr = 0x100 + (logIndex * sizeof(SensorData));
    if (addr + sizeof(SensorData) >= FRAM_SIZE) logIndex = 0;
    addr = 0x100 + (logIndex * sizeof(SensorData));
    framWrite(addr, (uint8_t*)data, sizeof(SensorData));
    logIndex++;
}

void setup()
{
    Serial.begin(115200);
    ESP_SERIAL.begin(115200);
    Wire.begin();
    Wire.setClock(400000);
    SPI.begin();

    const uint8_t magic[] = { 'M', '2', '5', '6', '0', '+' };
    uint8_t check[sizeof(magic)] = { 0 };
    framWrite(0x0000, magic, sizeof(magic));
    delay(10);
    framRead(0x0000, check, sizeof(check));
    
    Serial.println("Mega2560+ ready (Master mode)");
    Serial.print("FRAM check: ");
    Serial.println(memcmp(magic, check, sizeof(magic)) == 0 ? "OK" : "FAIL");
    Serial.println("SD card: not initialized (library issue)");
    
    delay(1000);
}

void loop()
{
    static uint32_t lastRequest = 0;
    uint32_t now = millis();
    
    // Request sensor data from ESP32 every 2 seconds
    if (now - lastRequest >= 2000)
    {
        lastRequest = now;
        
        ESP_SERIAL.write(CMD_GET_SENSORS);
        uint32_t start = millis();
        while (ESP_SERIAL.available() < 1 && millis() - start < 1000);
        
        if (ESP_SERIAL.available() > 0)
        {
            uint8_t resp = ESP_SERIAL.read();
            if (resp == RESP_SENSORS)
            {
                SensorData data;
                uint32_t start2 = millis();
                while (ESP_SERIAL.available() < (int)sizeof(SensorData) && millis() - start2 < 1000);
                
                if (ESP_SERIAL.available() >= (int)sizeof(SensorData))
                {
                    for (size_t i = 0; i < sizeof(SensorData); i++)
                        ((uint8_t*)&data)[i] = ESP_SERIAL.read();
                    ESP_SERIAL.read(); // checksum
                    
                    Serial.println("\n=== Sensor Data ===");
                    Serial.print("CO2: "); Serial.print(data.co2_ppm); Serial.println(" ppm");
                    Serial.print("Valid: 0x"); Serial.println(data.valid, HEX);
                    Serial.print("Timestamp: "); Serial.println(data.timestamp);
                    Serial.println("==================");
                    
                    // Log to FRAM
                    logToFRAM(&data);
                }
            }
        }
    }
    
    // Forward debug commands from USB to ESP32
    while (Serial.available())
        ESP_SERIAL.write(Serial.read());
}
