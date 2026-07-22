#include <SPI.h>
#include <Ethernet.h>
#include <PubSubClient.h>
#include "config.h"
#include "SensorManager.h"
#include "network.h"
#include "actuator.h"
#include "telemetry.h"
#include "rpc.h"

static char sharedBuf[200];
static EthernetClient ethClient;
static PubSubClient mqttClient(ethClient);
static unsigned long lastTelemetry = 0;

void setup() {
  Serial.begin(9600); Serial.println(F("Warehouse node booting"));
  sensor_begin(); actuators_begin(); telemetry_init(sharedBuf, sizeof(sharedBuf));
  rpc_init(&mqttClient, sharedBuf, sizeof(sharedBuf));
  mqttClient.setCallback(rpc_mqttCallback);
  network_begin(&mqttClient);
}
void loop() {
  network_maintain();
  SensorData data; sensors_read(&data);
  if (network_isConnected() && millis() - lastTelemetry >= TELEMETRY_INTERVAL) {
    lastTelemetry = millis(); telemetry_publishTelemetry(&data, actuators_getRelayState());
  }
  actuators_updateStatusLEDs(network_isConnected(), data.sensorError);
}
