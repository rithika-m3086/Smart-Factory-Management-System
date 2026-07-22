#ifndef SENSOR_MANAGER_H
#define SENSOR_MANAGER_H
#include <Arduino.h>
typedef struct { float temperature; float humidity; uint16_t ldrValue; uint8_t motionDetected; uint8_t doorOpen; uint8_t isDark; uint8_t sensorError; } SensorData;
void sensor_begin(void);
uint8_t sensors_read(SensorData* out);
#endif
