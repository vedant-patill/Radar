# Ultrasonic Radar System 📡

An Arduino-based radar that sweeps an ultrasonic sensor across 180° using a servo motor, detects objects within **150 cm**, and displays them live on a radar-style screen built with **Processing**.

If an object comes closer than **25 cm**, the **LED turns on** and the **servo stops**.

## Demo

[Add your video link or GIF here]

## Components

| Component | Quantity |
|---|---|
| Arduino Uno R3 | 1 |
| Ultrasonic sensor (HC-SR04) | 1 |
| Servo motor | 1 |
| LED (+ current-limiting resistor, e.g. 220 Ω) | 1 |
| Jumper wires, breadboard | as needed |

## Pin Connections

| Component | Pin | Arduino Pin |
|---|---|---|
| Ultrasonic sensor | Trig | D10 |
| Ultrasonic sensor | Echo | D11 |
| Ultrasonic sensor | VCC / GND | 5V / GND |
| Servo motor | Signal | D9 |
| Servo motor | VCC / GND | 5V / GND |
| LED | Anode (+) | D13 |
| LED | Cathode (−) | GND (via resistor) |

## Software

- **Arduino IDE**: firmware that sweeps the servo, reads distance, controls the LED and sends data over serial
- **Processing IDE** ([processing.org](https://processing.org)): reads the serial data and draws the radar display

## How It Works

1. The servo rotates the ultrasonic sensor from 0° to 180° and back.
2. At each angle, the sensor measures the distance to the nearest object.
3. The Arduino sends the angle and distance to the laptop over serial.
4. Processing draws the sweep line and plots detected objects (up to 150 cm).
5. If the distance is **below 25 cm**, the LED turns on and the servo stops until the object moves away.

## Getting Started

1. Wire the components as shown above.
2. Open the `.ino` file in the Arduino IDE and upload it to the Uno.
3. Close the Arduino Serial Monitor (it blocks the serial port).
4. Open the `.pde` file in Processing, set the correct serial port in the code, and click **Run**.

## Project Structure

```
├── radar_arduino/      # Arduino sketch (.ino)
├── radar_processing/   # Processing sketch (.pde)
└── README.md
```


## Author

Vedant
