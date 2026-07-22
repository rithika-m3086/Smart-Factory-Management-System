#include "telemetry.h"
#include "network.h"
static char* buffer = NULL; static uint8_t bufferLength = 0;
void telemetry_init(char* buf, uint8_t bufLen) { buffer = buf; bufferLength = bufLen; }
void telemetry_publishTelemetry(const SensorData* data, uint8_t relayState) {
  if (!buffer || !bufferLength) return;
  char temperature[8], humidity[8], lm35Temp[8];
  dtostrf(data->temperature, 1, 1, temperature);
  dtostrf(data->humidity, 1, 1, humidity);
  dtostrf(data->lm35Temp, 1, 1, lm35Temp);
  snprintf(buffer, bufferLength, "{\"temperature\":%s,\"humidity\":%s,\"lm35Temp\":%s,\"vibration\":%u,\"machineStatus\":%u,\"relayState\":%u,\"sensorError\":%u}", temperature, humidity, lm35Temp, data->vibration, data->machineStatus, relayState, data->sensorError);
  network_publish(TOPIC_TELEMETRY, buffer, 0);
}
void telemetry_publishAttributes(void) {}
