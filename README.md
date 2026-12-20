# Ultrasonic Radar

A radar built with an **Arduino Uno**, an **ultrasonic sensor** and an **8×8 LED matrix display**. The sensor measures the distance to nearby objects and the matrix shows what it detects.

---

## Design

<!-- Replace the path below with your screenshot, e.g. Design/circuit.png -->

![Ultrasonic Radar design](https://github.com/Hatidani/Ultrasonic_Radar/blob/305a9d0987201d1925f86db7c3ca27fad489ba0f/Design/radar.png))

*Figure 1: Circuit / design of the ultrasonic radar.*

---

## Components

| Component | Quantity |
|-----------|----------|
| Arduino Uno | 1 |
| Ultrasonic sensor (HC-SR04) <!-- TODO: confirm model --> | 1 |
| 8×8 LED matrix display (MAX7219) <!-- TODO: confirm driver --> | 1 |
| Servo motor <!-- TODO: confirm, used in Matrix_and_servo --> | 1 |
| Breadboard and jumper wires | – |
| USB cable | 1 |

## How It Works

1. The ultrasonic sensor sends out a sound pulse and times the echo that bounces back.
2. The Arduino converts the echo time into a distance.
3. The distance is drawn on the 8×8 matrix display.
4. The servo sweeps the sensor across an arc so it can scan the area in front of it. <!-- TODO: confirm -->

## Repository Structure

```
Ultrasonic_Radar/
├── Design/             # Circuit diagram and design screenshots
├── Matrix_and_servo/   # Code for the 8x8 matrix display and servo
├── sensor/             # Code for the ultrasonic sensor
└── README.md
```

## Wiring

<!-- TODO: fill in your actual pins -->

| Component | Component Pin | Arduino Pin |
|-----------|---------------|-------------|
| Ultrasonic sensor | VCC | 5V |
| Ultrasonic sensor | GND | GND |
| Ultrasonic sensor | TRIG | D_ |
| Ultrasonic sensor | ECHO | D_ |
| 8×8 Matrix | VCC | 5V |
| 8×8 Matrix | GND | GND |
| 8×8 Matrix | DIN | D_ |
| 8×8 Matrix | CS | D_ |
| 8×8 Matrix | CLK | D_ |
| Servo | Signal | D_ |

## Getting Started

### Prerequisites

- [Arduino IDE](https://www.arduino.cc/en/software)
- Required libraries (install via *Sketch → Include Library → Manage Libraries*):
  - Servo

### Installation

1. Clone the repository:
   ```bash
   git clone https://github.com/Hatidani/Ultrasonic_Radar.git
   ```
2. Build the circuit as shown in the **Design** section.
3. Open the sketch in `sensor/` to test the ultrasonic sensor.
4. Open the sketch in `Matrix_and_servo/` to test the display and servo.
5. Select **Arduino Uno** under *Tools → Board*, choose your port, then click **Upload**.

## Usage

Power the Arduino over USB. The sensor starts scanning and the matrix display shows the detected objects. Move an object in front of the sensor to see the display change.

## Future Improvements

- TODO: e.g. add a buzzer alert for close objects
- TODO: e.g. show distance readings on an LCD

## Author

**Hatidani Choto**
GitHub: [@Hatidani](https://github.com/Hatidani)
