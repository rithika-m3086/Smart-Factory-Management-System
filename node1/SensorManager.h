#ifndef SENSOR_MANAGER_H
#define SENSOR_MANAGER_H
#include <Arduino.h>
typedef struct { float temperature; float humidity; float lm35Temp; uint16_t vibration; uint8_t machineStatus; uint8_t sensorError; } SensorData;
void sensor_begin(void);
uint8_t sensors_read(SensorData* out);
#endif
