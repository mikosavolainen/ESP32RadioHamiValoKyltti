# ESP32 Radio Relay Control (RadioHami Valo Kyltti by OH3CYT)

A WiFi-enabled relay control system built with ESP32 and Arduino framework using PlatformIO. This project allows remote control of two electromagnetic relays via HTTP requests over a local WiFi network.

## Features

- **WiFi Connectivity**: Connects to a configured WiFi network automatically
- **Web Server**: Built-in HTTP web server for easy control
- **Dual Relay Control**: Manages two independent relays (GPIO23 and GPIO22)
- **Active-LOW Logic**: Relays are activated with LOW signal and deactivated with HIGH signal
- **RESTful Endpoints**: Simple HTTP GET endpoints for relay control
- **Serial Logging**: Debug output via serial communication (115200 baud)

## Hardware Requirements

- ESP32 microcontroller
- 2x Electromagnetic relays (Active-LOW)
- WiFi network connectivity
- USB cable for programming and power

## GPIO Configuration

- **GPIO23 (pinD1)**: First relay control pin
- **GPIO22 (pinD2)**: Second relay control pin

## Network Configuration

Edit the following in `src/main.cpp`:

```cpp
const char* ssid = "OMA SSID";
const char* password = "OMA SALASANA";
```

## API Endpoints

| Endpoint | Method | Description | Response |
|----------|--------|-------------|----------|
| `/` | GET | Check server status | Server active message |
| `/d1/on` | GET | Turn relay D1 ON (GPIO23 → LOW) | Confirmation message |
| `/d1/off` | GET | Turn relay D1 OFF (GPIO23 → HIGH) | Confirmation message |
| `/d2/on` | GET | Turn relay D2 ON (GPIO22 → LOW) | Confirmation message |
| `/d2/off` | GET | Turn relay D2 OFF (GPIO22 → HIGH) | Confirmation message |

## Build and Upload

### Using PlatformIO

```bash
# Build the project
platformio run

# Upload to ESP32 via COM4
platformio run --target upload --upload-port COM4

# Monitor serial output
platformio monitor
```

### Using VS Code

1. Click the PlatformIO icon in the left sidebar
2. Select "Build" to compile
3. Select "Upload" to flash to the device
4. Select "Monitor" to view serial output

## Usage

1. Power on the ESP32
2. Device connects to configured WiFi network
3. Check serial monitor for the assigned IP address
4. Send HTTP GET requests to control relays:

```bash
curl http://<ESP32_IP>/d1/on
curl http://<ESP32_IP>/d1/off
curl http://<ESP32_IP>/d2/on
curl http://<ESP32_IP>/d2/off
```

## Serial Output

After power-up, the device outputs:
- WiFi connection status
- Assigned IP address
- HTTP server startup confirmation
- Request confirmations when relays are controlled

Baud rate: **115200**

## Relay Logic

- **Active-LOW Configuration**: 
  - `digitalWrite(pin, LOW)` → Relay ON
  - `digitalWrite(pin, HIGH)` → Relay OFF

## Troubleshooting

- **WiFi not connecting**: Verify SSID and password are correct
- **Can't upload**: Check COM port setting in platformio.ini
- **No serial output**: Verify baud rate is 115200
- **Relay not responding**: Check GPIO pins are correctly wired

## Project Structure

```
ESP32RadioHamiValoKyltti/
├── src/
│   └── main.cpp          # Main application code
├── include/              # Header files
├── lib/                  # External libraries
├── platformio.ini        # PlatformIO configuration
└── README.md            # This file
```

## License

This project is provided as-is for educational and personal use ONLY.
