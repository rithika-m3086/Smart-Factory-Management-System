#include "actuator.h"
#include "config.h"

static uint8_t relayState = 0;
static uint8_t blinkState = 0;
static unsigned long lastBlinkTime = 0;

void actuators_begin(void) {
  pinMode(PIN_LED_GREEN, OUTPUT); pinMode(PIN_LED_YELLOW, OUTPUT);
  pinMode(PIN_LED_RED, OUTPUT); pinMode(PIN_RELAY, OUTPUT);
  actuators_setRelay(0);
}
void actuators_setRelay(uint8_t on) { relayState = on ? 1 : 0; digitalWrite(PIN_RELAY, relayState ? HIGH : LOW); }
uint8_t actuators_getRelayState(void) { return relayState; }
void actuators_updateStatusLEDs(uint8_t mqttConnected, uint8_t sensorError) {
  digitalWrite(PIN_LED_RED, mqttConnected ? LOW : HIGH);
  digitalWrite(PIN_LED_GREEN, mqttConnected ? HIGH : LOW);
  if (!mqttConnected || !sensorError) { digitalWrite(PIN_LED_YELLOW, LOW); return; }
  if (millis() - lastBlinkTime >= 500UL) {
    lastBlinkTime = millis(); blinkState = !blinkState;
    digitalWrite(PIN_LED_YELLOW, blinkState ? HIGH : LOW);
  }
}
