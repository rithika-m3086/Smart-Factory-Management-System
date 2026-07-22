#include "SensorManager.h"
#include "config.h"
#include <DHT.h>
static DHT dht(PIN_DHT, DHT_TYPE);
static float lastTemp = NAN, lastHumidity = NAN;
static unsigned long lastDhtRead = 0;
void sensor_begin(void) { pinMode(PIN_BUTTON, INPUT_PULLUP); dht.begin(); }
static uint16_t readVibration(void) { uint32_t sum = 0; for (uint8_t i = 0; i < 4; ++i) sum += analogRead(PIN_VIBRATION); return sum / 4; }
uint8_t sensors_read(SensorData* out) {
  if (!lastDhtRead || millis() - lastDhtRead >= DHT_READ_INTERVAL) {
    lastDhtRead = millis(); float t = dht.readTemperature(), h = dht.readHumidity();
    if (!isnan(t) && !isnan(h)) { lastTemp = t; lastHumidity = h; }
  }
  out->sensorError = isnan(lastTemp) || isnan(lastHumidity);
  out->temperature = out->sensorError ? 0.0f : lastTemp;
  out->humidity = out->sensorError ? 0.0f : lastHumidity;
  out->lm35Temp = analogRead(PIN_LM35) * (500.0f / 1023.0f);
  out->vibration = readVibration();
  out->machineStatus = digitalRead(PIN_BUTTON) == LOW;
  return !out->sensorError;
}
