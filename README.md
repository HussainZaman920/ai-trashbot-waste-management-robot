# AI TrashBot — ESP32 Waste Management Robot

A student robotics project exploring a mobile robot for waste pickup and material sorting. The prototype combines an ESP32 web-controlled 4WD chassis and 4-DOF servo arm with a separate Arduino Mega bin-rotation demonstration.

## Project status

The modules were demonstrated independently. The final integrated autonomous workflow—detecting trash, driving to it, picking it up, and sorting it—was not completed. The source sketches are prototype code and may need pin, power, and hardware adjustments before use.

## Repository contents

- `firmware/TRASHBOT_CAR_CODE.ino` — ESP32 soft-AP web interface for driving the chassis and commanding four arm servos through a PCA9685 PWM driver.
- `firmware/SORTING_BIN_CODE.ino` — Arduino Mega servo sweep for the standalone rotating-bin proof of concept.
- `docs/AI-TrashBot-report-public.docx` — project report with student names and IDs redacted for public sharing.

## Hardware described in the report

ESP32, Arduino Mega (used for the standalone bin module), L298N motor driver, 4WD chassis, PCA9685 servo driver, 4-DOF arm, servos, ultrasonic sensors, buck converters, and battery packs.

## ESP32 setup

1. Install the Arduino ESP32 board package and the Adafruit PWM Servo Driver library.
2. Review the pin assignments in `TRASHBOT_CAR_CODE.ino` and adapt them to your wiring.
3. Change `CHANGE_THIS_PASSWORD` in the sketch to a unique Wi-Fi password before uploading.
4. Connect to the `TrashBot` access point and open the ESP32's local web server address (typically `192.168.4.1`).

The sketch uses GPIO 12 and 13; check your ESP32 board's boot strapping requirements before wiring those pins. Power motors and servos from appropriately rated supplies, with a common ground to the controller.

## Bin rotation setup

Upload `SORTING_BIN_CODE.ino` to an Arduino Mega with a servo signal connected to pin 3. The sketch repeatedly sweeps from 0° to 180° and returns to 0°; it is a demonstration cycle, not a sensor-triggered sorting controller.

## Limitations

The report documents integration, power, and controller-capacity challenges. The included car sketch implements manual web control; it does not include a complete autonomous trash detection or pickup routine. The bin sketch runs independently and is not linked to the ESP32 car.

## Project team

This project was submitted as a group semester project for Introduction to Data Science at the National University of Computer and Emerging Sciences. The public report copy redacts personal names and student IDs.

## Project photos

### Prototype with arm raised

![TrashBot prototype with robotic arm raised](pictures/AI-TrashBot-2.jpeg)

### Prototype with arm lowered

![TrashBot prototype with robotic arm lowered](pictures/AI-TrashBot-1.jpeg)
