#include "SensorManager.h"
#include "config.h"
#include <DHT.h>
static DHT dht(PIN_DHT, DHT_TYPE);
static float lastTemp = NAN, lastHumidity = NAN;
static unsigned long lastDhtRead = 0;
void sensor_begin(void) { pinMode(PIN_PIR, INPUT); pinMode(PIN_DOOR, INPUT_PULLUP); dht.begin(); }
uint8_t sensors_read(SensorData* out) {
  if (!lastDhtRead || millis() - lastDhtRead >= DHT_READ_INTERVAL) {
    lastDhtRead = millis(); float t = dht.readTemperature(), h = dht.readHumidity();
    if (!isnan(t) && !isnan(h)) { lastTemp = t; lastHumidity = h; }
  }
  out->sensorError = isnan(lastTemp) || isnan(lastHumidity);
  out->temperature = out->sensorError ? 0.0f : lastTemp;
  out->humidity = out->sensorError ? 0.0f : lastHumidity;
  out->ldrValue = analogRead(PIN_LDR);
  out->isDark = out->ldrValue < LDR_DARK_THRESH;
  out->motionDetected = digitalRead(PIN_PIR) == HIGH;
  out->doorOpen = digitalRead(PIN_DOOR) == LOW;
  return !out->sensorError;
}
