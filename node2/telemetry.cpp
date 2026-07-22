#include "telemetry.h"
#include "network.h"
static char* buffer = NULL; static uint8_t bufferLength = 0;
void telemetry_init(char* buf, uint8_t bufLen) { buffer = buf; bufferLength = bufLen; }
void telemetry_publishTelemetry(const SensorData* data, uint8_t relayState) {
  if (!buffer || !bufferLength) return;
  char temperature[8], humidity[8];
  dtostrf(data->temperature, 1, 1, temperature);
  dtostrf(data->humidity, 1, 1, humidity);
  snprintf(buffer, bufferLength, "{\"temperature\":%s,\"humidity\":%s,\"ldrValue\":%u,\"isDark\":%u,\"motionDetected\":%u,\"doorOpen\":%u,\"relayState\":%u,\"sensorError\":%u}", temperature, humidity, data->ldrValue, data->isDark, data->motionDetected, data->doorOpen, relayState, data->sensorError);
  network_publish(TOPIC_TELEMETRY, buffer, 0);
}
void telemetry_publishAttributes(void) {}
