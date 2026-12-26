# Embedded Projects

Small Arduino and ESP32 builds.

| Project | Board | Description |
|---|---|---|
| [obstacle_avoiding_car](obstacle_avoiding_car/) | Arduino | Detects obstacles with a servo-mounted ultrasonic sensor and turns toward the clearer side |
| [remote-controlled-car](remote-controlled-car/) | ESP32 | Driven from a phone browser over the ESP32's own WiFi hotspot |

## Hardware
- 4 DC motors on a car chassis
- L298N motor driver
- 3 × 3.7 V batteries
- Obstacle car: ultrasonic sensor and servo

## Upload
1. Open the project's `.ino` in the Arduino IDE.
2. Select your board and port.
3. Upload.

Pin assignments are at the top of each sketch.

## Remote control
1. Join the `Remote Controlled Car` WiFi network (password in the sketch).
2. Open `http://192.168.4.1`.
3. Hold a button to move; release to stop.

The car also stops if commands stop arriving for 500 ms.