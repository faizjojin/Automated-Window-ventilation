# Automatic Window Ventilation Model

An Arduino-based model that opens and closes a window automatically
based on room temperature.

## Demo
| Window closed | Window open |
|---|---|
| ![Window closed](circuit_window_closed.jpeg) | ![Window open](circuit_window_open.jpeg) |

## How it works
A DHT11 sensor reads the room temperature. An Arduino UNO compares it
with a set limit and controls an SG90 servo connected to the window.
Above 31 °C the window opens; at or below 30 °C it closes. The two
limits are different on purpose (hysteresis), so the window doesn't
flutter near one value. A 16x2 I2C LCD shows the temperature and the
window state.

## Components
- Arduino UNO
- DHT11 temperature sensor
- SG90 servo motor
- 16x2 LCD with I2C backpack (address 0x27)
- Breadboard and jumper wires

## Wiring
| Part | Pin |
|---|---|
| DHT11 data | D2 |
| Servo signal | D9 |
| LCD SDA | A4 |
| LCD SCL | A5 |
| All VCC | 5V |
| All GND | GND |

## Libraries
- DHT sensor library (Adafruit)
- LiquidCrystal I2C (Frank de Brabander)
- Servo (built in)

## Author
Faiz Mohamed Jojin
