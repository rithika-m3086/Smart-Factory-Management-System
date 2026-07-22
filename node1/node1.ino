//include required libraries
#include <SPI.h>
#include <Ethernet.h>
#include <PubSubClient.h>
#include <DHT.h>

#include "config.h"
#include "SensorManager.h"
#include "network.h"
#include "actuator.h"
#include "telemetry.h"
#include "rpc.h"

static char sharedBuf[200];

static EthernetClient ethClient;
static PubSubClient mqttClient(ethClient);

unsigned long lastTelemetry = 0;

void setup() 
{
  Serial.begin(9600);
  Serial.print("Node1 is booting...");

  // put your setup code here, to run once:
   // initilase sensor 
   sensor_begin();

   telemetry_init(sharedBuf , sizeof(sharedBuf));
   rpc_init(&mqttClient, sharedBuf, sizeof(sharedBuf));
   //initialise actutors
   actuators_begin();
   // coonect board to internet and mqtt
  
   network_begin(&mqttClient);
   mqttClient.setCallback(rpc_mqttCallback);

   digitalWrite(PIN_LED_RED, LOW);

}

void loop() 
{
  // put your main code here, to run repeatedly:
  network_maintain();
  //read data from the sensors 
  SensorData data;
  sensors_read(&data);
  //publish to the cloud 
  if(network_isConnected())
  {
    unsigned long now = millis();
    if ( now -lastTelemetry >= TELEMETRY_INTERVAL)
    {
      lastTelemetry = now;
      telemetry_publishTelemetry(&data, actuators_getRelayState());
    }
  }
  actuators_updateStatusLEDs(network_isConnected(), data.sensorError);
}
