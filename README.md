# Smart Parking System

An Arduino Uno prototype that uses two infrared (IR) sensors to detect vehicles, a servo motor to move a model gate barrier, and a 16×2 LCD to show how many parking spaces are available. Developed as a CS23303 mini project in the Department of Computer Science and Engineering at Anna University.

## How it works

1. When the entry sensor detects a vehicle and space is available, the Arduino opens the gate and decreases the available-slot count after entry.

2. When a vehicle leaves, the system increases the available-slot count.

3. The servo returns the barrier to its closed position after passage. The LCD shows the updated count and indicates when parking is full.

The prototype combines digital sensor inputs, embedded C++ logic, servo position control, and an I²C display.

## Hardware

| Component | Purpose |
| - | - |
| Arduino Uno | Reads the sensors and controls the gate and display |
| 2 IR sensor modules | Detect vehicles at the entry and exit points |
| SG90-type servo motor | Moves the model gate barrier |
| 16×2 LCD with I²C interface | Shows available spaces and parking status |
| Breadboard and jumper wires | Connect the modules and distribute power |
| USB cable | Powers and programs the Arduino Uno |

## Wiring

| Component | Signal | Arduino Uno |
| - | - | - |
| Entry IR sensor | OUT | D2 |
| Exit IR sensor | OUT | D3 |
| I²C LCD | SDA | A4 |
| I²C LCD | SCL | A5 |
| Servo motor | Signal | Match the pin in the sketch |
| Both IR sensors, LCD, and servo | VCC and GND | 5V and common GND in the documented prototype |

> The report lists **D4** for the servo signal in the circuit design and **D6** in the assembly procedure. Check the servo’s `attach(...)` call in the sketch before connecting the signal wire.

## Setup and testing

1. Wire the components as shown above and check that they share a common ground.

2. Open the Arduino sketch in the Arduino IDE. Install the LCD and servo libraries referenced by its `#include` lines.

3. Connect the Uno over USB, select **Arduino Uno** and the correct port, then upload the sketch.

4. Use a small object to simulate an entering vehicle. Check that the barrier opens, returns to its closed position after passage, and the available count decreases by one.

5. Simulate an exiting vehicle and check that the available count increases by one.

6. Simulate enough entries to fill the lot. Check that the LCD displays the full status.

The original circuit diagram, sketch screenshot, and prototype photos are in the project report.

## Future improvements

- Add RFID-based access for authorized vehicles.

- Display parking availability remotely over Wi-Fi or Bluetooth.

- Use a camera and image processing to recognize number plates.

## Team

K Nithish Kumar, V Venkatesh, Shivram, Faraz Yusuf, Bharath, and Haasai Mani.
