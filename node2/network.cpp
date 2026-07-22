#include "network.h"
static PubSubClient* mqtt = NULL; static byte mac[6] = NODE_MAC; static unsigned long lastReconnectTime = 0;
static void connectMqtt(void) { if (mqtt->connect(CLIENT_ID, ACCESS_TOKEN, NULL)) { mqtt->subscribe(TOPIC_RPC_REQUEST); Serial.println(F("MQTT connected")); } else { Serial.print(F("MQTT failed, state=")); Serial.println(mqtt->state()); } }
void network_begin(PubSubClient* mqttClient) { mqtt = mqttClient; Ethernet.begin(mac); mqtt->setServer(TB_SERVER, TB_PORT); connectMqtt(); }
void network_maintain(void) { Ethernet.maintain(); if (mqtt->connected()) mqtt->loop(); else if (millis() - lastReconnectTime >= RECONNECT_INTERVAL) { lastReconnectTime = millis(); connectMqtt(); } }
uint8_t network_isConnected(void) { return mqtt && mqtt->connected(); }
uint8_t network_publish(const char* topic, const char* payload, uint8_t retain) { return mqtt && mqtt->publish(topic, payload, retain); }
uint8_t network_subscribe(const char* topic) { return mqtt && mqtt->subscribe(topic); }
