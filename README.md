# Automatic Rain-Sensor Awning

An Arduino Nano project that protects clothes from sudden rain. A rain sensor detects water, and a servo motor opens a plastic canopy over a small clothes drying rack model. When the rain stops and the sensor dries, the canopy closes again. A 16x2 I2C LCD shows the current status.

Built by Group 3, Faculty of Engineering, Capital University, under the supervision of Dr. Eng. Abdelaziz Ismail.

## How it works

The rain sensor gives an analog value between 0 and 1023 (about 1023 when dry, lower when wet). The Arduino reads it every 100 ms:

| State | Condition | Action |
|---|---|---|
| Rain | Value below 600 for 1.5 seconds | Servo moves to 110° (canopy open). LCD shows `RAINING` / `CANOPY OPEN` |
| Dry | Value above 750 for 10 seconds | Servo moves back to 0° (canopy closed). LCD shows `NO RAIN` / `CANOPY CLOSED` |
| In between | Value from 600 to 750 | Nothing changes |

The gap between the two thresholds and the timers prevent false alarms and stop the motor from shaking between open and closed. A `canopyOpen` state variable makes sure the servo and LCD update only when the state changes. The rain value is also printed on the Serial Monitor (9600 baud) for testing.

## Components

| # | Component | Role |
|---|---|---|
| 1 | Arduino Nano | Main controller |
| 2 | Rain sensor (plate + module) | Detects water, analog output |
| 3 | Servo motor (MG995) | Opens and closes the canopy |
| 4 | 16x2 LCD with I2C module | Shows the system status |
| 5 | 5V 2A power adapter | Separate power for the servo |
| 6 | 1000 µF capacitor | Smooths voltage drops when the servo moves |
| 7 | Jumper wires and breadboard | Connections |
| 8 | Plastic canopy and rack model | Mechanical part |

## Wiring

| From | To |
|---|---|
| Rain module VCC / GND / AO | Nano 5V / GND / A0 |
| LCD I2C VCC / GND / SDA / SCL | Nano 5V / GND / A4 / A5 |
| Servo signal (orange) | Nano D9 |
| Servo red / brown | Adapter +5V / GND |
| Adapter GND | Nano GND (common ground) |
| Capacitor (+ / -) | Adapter +5V / GND |

**Important:** the servo must be powered from the separate 5V 2A adapter, not from the Arduino. The MG995 draws a high current when it moves, which can make the Arduino restart. The adapter ground must be connected to the Arduino ground.

## Libraries

- `Servo`
- `Wire`
- `LiquidCrystal_I2C`

## Getting started

1. Wire the circuit as described above.
2. Open the `.ino` file in the Arduino IDE.
3. Install the `LiquidCrystal_I2C` library from the Library Manager if needed.
4. Select **Arduino Nano** and the correct processor and port, then upload.
5. Open the Serial Monitor at 9600 baud to see the rain values.

If the LCD stays blank, run an I2C scanner and change the address in `LiquidCrystal_I2C lcd(0x27, 16, 2);`. Adjust the blue potentiometer on the I2C module for contrast.

## Settings you can change

```cpp
const int RAIN_THRESHOLD = 600;   // below this = rain
const int DRY_THRESHOLD  = 750;   // above this = dry
canopyServo.write(110);           // canopy open angle
```

## Problems we faced

- Random sensor values with a dry sensor: the AO pin was not connected (floating pin).
- Servo shaking or moving back and forth: fixed with a separate 5V 2A adapter, a common ground and a 1000 µF capacitor.
- LCD with light but no text: fixed by adjusting the contrast potentiometer.
- Unknown LCD address: found with an I2C scanner (0x27).

## Possible improvements

- Use a higher-torque motor with a gear system for a real full-size rack.
- Add a limit switch to confirm that the canopy is fully open or closed.
- Add a buzzer or a mobile notification when rain starts.
