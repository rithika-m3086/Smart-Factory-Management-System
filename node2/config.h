#pragma once
// Add this device's ThingsBoard access token locally; never commit a real token.
#define ACCESS_TOKEN "REPLACE_WITH_NODE2_ACCESS_TOKEN"
#define NODE_MAC { 0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0x02 }
#define TB_SERVER "mqtt.thingsboard.cloud"
#define TB_PORT 1883
#define CLIENT_ID "WarehouseNode001"
#define TOPIC_TELEMETRY "v1/devices/me/telemetry"
#define TOPIC_RPC_REQUEST "v1/devices/me/rpc/request/+"
#define TOPIC_RPC_RESPONSE "v1/devices/me/rpc/response/"
#define TELEMETRY_INTERVAL 5000UL
#define RECONNECT_INTERVAL 5000UL
#define DHT_READ_INTERVAL 2500UL
#define DHT_TYPE DHT22
#define RPC_ID_SIZE 12
#define LDR_DARK_THRESH 300
#define PIN_DHT 2
#define PIN_PIR 3
#define PIN_RELAY 4
#define PIN_LED_GREEN 5
#define PIN_LED_YELLOW 6
#define PIN_DOOR 7
#define PIN_LED_RED 8
#define PIN_LDR A0
