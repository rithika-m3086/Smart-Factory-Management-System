#ifndef ACTUATOR_H
#define ACTUATOR_H

#include <Arduino.h>

void actuators_begin(void);
void actuators_setRelay(uint8_t on);
uint8_t actuators_getRelayState(void);
void actuators_updateStatusLEDs(uint8_t mqttConnected, uint8_t sensorError);

#endif
