# Smart Perimeter Guard

An Arduino Uno tamper and proximity alarm for a small box, gate or storage area. A tilt switch and an ultrasonic sensor feed a priority-based controller that drives a servo gate arm, an LED and a buzzer.

**Stack:** Arduino (C++), Arduino Uno, HC-SR04 ultrasonic sensor, tilt switch, micro servo, active buzzer, LED. Built and tested in Tinkercad Circuits.

## How it works

The loop checks three states in priority order, so only one behaviour drives the outputs at a time:

| Priority | Condition | LED | Buzzer | Servo |
| --- | --- | --- | --- | --- |
| 1 | Tilt switch triggered (box picked up or tipped) | On | Continuous 1 kHz tone | 0°, locked shut |
| 2 | Object within 15 cm of the ultrasonic sensor | On | Short 1.5 kHz beeps | 90°, warning arm raised |
| 3 | Neither | Off | Silent | 0°, closed |

The system returns to idle on its own once the box is level and nothing is close. Each state is also logged to the serial monitor at 9600 baud.

## Wiring

| Component | Pin | Arduino |
| --- | --- | --- |
| Tilt switch | Signal leg / other leg | D2 / GND |
| HC-SR04 | VCC / TRIG / ECHO / GND | 5V / D9 / D10 / GND |
| Servo | Signal / VCC / GND | D6 / 5V / GND |
| LED (via 220 Ω resistor) | Anode / cathode | D13 / GND |
| Buzzer | + / − | D8 / GND |

`project-page.html` has the full wiring diagram, pin table and write-up. Download it and open it in a browser to view.

## Running it

1. Open `smart_perimeter_guard/smart_perimeter_guard.ino` in the Arduino IDE (it uses the built-in `Servo` library).
2. Select **Arduino Uno** and upload.
3. Open the serial monitor at 9600 baud to watch the status messages.

## Notes

- `TILT_ACTIVE` sets which pin level counts as tilted. It is `LOW` for a pushbutton stand-in, as used in Tinkercad. An SW-520D ball switch is closed when upright, so set it to `HIGH` for that part.
- Under load the servo can draw more current than the board should supply. If it jitters or resets the board, power it from an external 5 V supply and connect the grounds.
- Adjust `proximityThresholdCm` to suit the size of the enclosure.
