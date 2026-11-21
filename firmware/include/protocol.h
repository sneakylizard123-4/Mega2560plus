#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <Arduino.h>

// Commands from Mega (master) to ESP32 (slave)
#define CMD_PING 0x01
#define CMD_GET_SENSORS 0x02
#define CMD_GET_STATUS 0x03
#define CMD_START_LOGGING 0x04
#define CMD_STOP_LOGGING 0x05
#define CMD_WIFI_CONNECT 0x06
#define CMD_WIFI_STATUS 0x07

// Responses from ESP32 to Mega
#define RESP_ACK 0x80
#define RESP_NAK 0x81
#define RESP_PING 0x82
#define RESP_SENSORS 0x83
#define RESP_STATUS 0x84
#define RESP_LOGGING 0x85
#define RESP_WIFI_STATUS 0x86

// Sensor data packet structure
struct SensorData {
    float temperature;
    float humidity;
    float pressure;
    float gas_resistance;
    uint16_t co2_ppm;
    int16_t accel_x, accel_y, accel_z;
    int16_t gyro_x, gyro_y, gyro_z;
    uint32_t timestamp;
    uint8_t valid; // bitmask of valid sensors
};

#endif
