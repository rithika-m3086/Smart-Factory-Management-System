# Smart Factory Monitoring System

> Two Arduino Ethernet nodes that monitor a production line and warehouse, publish live telemetry to ThingsBoard Cloud, and support remote relay control.

![Platform](https://img.shields.io/badge/platform-Arduino-00979D?logo=arduino&logoColor=white)
![Protocol](https://img.shields.io/badge/protocol-MQTT-660066?logo=mqtt&logoColor=white)
![Cloud](https://img.shields.io/badge/cloud-ThingsBoard-FF6B00)

## Overview

This project demonstrates a compact industrial IoT architecture for monitoring two distinct factory zones. Each Arduino node reads local sensors, connects to ThingsBoard over MQTT through Ethernet, and sends telemetry every five seconds. The cloud dashboard provides visual monitoring, historic data, alarms, and remote relay control.

```mermaid
flowchart LR
    F[Factory Node<br/>DHT22 · LM35 · vibration · machine input] -->|MQTT telemetry / RPC| TB[ThingsBoard Cloud]
    W[Warehouse Node<br/>DHT22 · PIR · door · LDR] -->|MQTT telemetry / RPC| TB
    TB --> D[Dashboard · alerts · history]
    TB -->|setRelay| F
    TB -->|setRelay| W
```

## Features

- Separate factory and warehouse firmware with unique MQTT identities
- Ethernet-based MQTT connection management and automatic reconnection
- ThingsBoard telemetry, dashboard export, and server-side RPC support
- Remote relay switching using `setRelay`
- Local MQTT and sensor-health status LEDs
- Safe DHT22 sampling cadence with cached readings
- No production credentials committed to source control

## Repository structure

```text
.
├── node1/                    # Factory / production-line firmware
│   ├── node1.ino             # Arduino sketch entry point
│   ├── SensorManager.*        # DHT22, LM35, vibration and machine-input readings
│   ├── actuator.*             # Relay and status LEDs
│   ├── network.*              # Ethernet and MQTT lifecycle
│   ├── telemetry.*            # ThingsBoard JSON telemetry
│   ├── rpc.*                  # ThingsBoard RPC handler
│   ├── config.h               # Local device configuration
│   ├── node(1).pcf           # Simulation configuration
│   ├── untitled.pzw          # Simulation project
│   └── smart_factory.json    # ThingsBoard dashboard export
├── node2/                    # Warehouse firmware
│   ├── node2.ino
│   ├── SensorManager.*
│   ├── actuator.*
│   ├── network.*
│   ├── telemetry.*
│   ├── rpc.*
│   ├── config.h
│   └── node(2).pcf           # Simulation configuration
├── .gitignore
└── README.md
```

## Hardware

### Node 1 — Factory monitoring

| Component | Pin | Purpose |
| --- | :---: | --- |
| DHT22 | D2 | Ambient temperature and humidity |
| Machine-state input | D3 | Active-low equipment status |
| Relay module | D4 | Remotely controlled load |
| Green / yellow / red LEDs | D5 / D6 / D7 | Connection and sensor-health status |
| Vibration sensor | A0 | Averaged analogue vibration reading |
| LM35 | A1 | Local equipment temperature |

### Node 2 — Warehouse monitoring

| Component | Pin | Purpose |
| --- | :---: | --- |
| DHT22 | D2 | Warehouse temperature and humidity |
| PIR sensor | D3 | Motion detection |
| Relay module | D4 | Remotely controlled load |
| Green / yellow LEDs | D5 / D6 | Connection and sensor-health status |
| Door switch | D7 | Active-low door-open input |
| Red LED | D8 | MQTT-disconnected status |
| LDR | A0 | Ambient-light measurement |

## Telemetry

Telemetry is published to `v1/devices/me/telemetry` every five seconds.

| Node | Telemetry keys |
| --- | --- |
| Factory | `temperature`, `humidity`, `lm35Temp`, `vibration`, `machineStatus`, `relayState`, `sensorError` |
| Warehouse | `temperature`, `humidity`, `ldrValue`, `isDark`, `motionDetected`, `doorOpen`, `relayState`, `sensorError` |

`sensorError` remains `1` until a valid DHT22 reading is available, preventing invalid sensor data from being mistaken for a real zero value.

## Software requirements

- Arduino IDE 2.x or Arduino CLI
- Arduino board with an Ethernet shield/module compatible with the `Ethernet` library
- [PubSubClient](https://github.com/knolleary/pubsubclient)
- [Adafruit DHT Sensor Library](https://github.com/adafruit/DHT-sensor-library)
- Adafruit Unified Sensor dependency

## Getting started

1. Create two devices in ThingsBoard: **Factory Node** and **Warehouse Node**.
2. Copy each device's MQTT access token into the appropriate configuration file:

   ```cpp
   // node1/config.h or node2/config.h
   #define ACCESS_TOKEN "YOUR_DEVICE_ACCESS_TOKEN"
   ```

3. Check `TB_SERVER` and `TB_PORT` in both `config.h` files. The defaults target ThingsBoard Cloud over MQTT on port `1883`.
4. Open `node1/node1.ino` in Arduino IDE, select the target board and port, and upload the factory firmware.
5. Repeat for `node2/node2.ino` and the warehouse board.
6. Open Serial Monitor at **9600 baud** to verify the MQTT connection.

Each node already has a unique MAC address and MQTT client ID. Keep them unique when extending the system.

## ThingsBoard dashboard and remote control

Import [`node1/smart_factory.json`](node1/smart_factory.json) in ThingsBoard's dashboard import screen. The exported dashboard contains the original tenant's device IDs, so replace its data sources with your two newly created devices after import.

Both nodes subscribe to `v1/devices/me/rpc/request/+` and support these server-side RPC commands:

| Method | Parameters | Description |
| --- | --- | --- |
| `setRelay` | `true` or `false` | Switches the local relay |
| `getStatus` | `null` | Returns relay state and uptime |

Example request:

```json
{
  "method": "setRelay",
  "params": true
}
```

## LED indicators

| State | Red | Green | Yellow |
| --- | :---: | :---: | :---: |
| MQTT disconnected | On | Off | Off |
| Connected and sensor healthy | Off | On | Off |
| Connected, awaiting valid DHT22 reading | Off | On | Blinking |

## Security and deployment notes

- Access tokens are deliberately placeholders. Never commit real ThingsBoard credentials; rotate any token that was previously exposed.
- MQTT port `1883` is suitable for a prototype or trusted lab network. Use TLS, credential rotation, and network segmentation for real deployments.
- The relay defaults to **off** at startup. Use an appropriately rated relay module and keep mains wiring isolated from low-voltage electronics.
- Compiled Arduino output is ignored by Git. Build locally instead of committing `.elf`, `.hex`, `.bin`, `.eep`, or `build/` files.

## Project status

The firmware structure, telemetry model, RPC routing, and source-control hygiene are ready for GitHub. Before deployment, configure valid ThingsBoard tokens and compile/upload each sketch against the exact target board and installed libraries.
