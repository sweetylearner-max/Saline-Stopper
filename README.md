# Saline Stopper

Design and Development of Lead Screw and Nut Mechanism based Saline Scroll Button Stopper for Patient Safety.

**Status:** Prototype under development. Not clinically validated. Do not use on patients.

## Problem
If a saline bottle becomes empty and is not noticed, air may enter the IV line or blood may flow back into the tube.

## Idea
An ESP32 drives a NEMA 17 stepper motor. The motor turns a T8 lead screw, and a nut moves a pusher that operates the IV set's scroll button. A mobile app gives Clockwise, Anti-clockwise and Stop control over Wi-Fi.

Automatic closing on a saline-empty signal is included in the code but **disabled by default** (`USE_EMPTY_SIGNAL = false`) until the detector is connected and tested.

## Components
ESP32, A4988 driver, NEMA 17 stepper motor, T8 lead screw and nut, guide rods, bottom limit switch, 12 V supply.

## Wiring
| Signal | ESP32 |
|---|---|
| STEP | GPIO 26 |
| DIR | GPIO 27 |
| ENABLE | GPIO 25 |
| Limit switch (NO, COM to GND) | GPIO 33 |
| Saline-empty signal (through 10k / 20k divider) | GPIO 34 |
| A4988 VDD | 3.3 V |

Motor power comes from the 12 V supply. Join all grounds.

## How to run
1. Open `SalineStopper.ino` in Arduino IDE, select **ESP32 Dev Module** and upload.
2. Connect the phone to the Wi-Fi network `SalineStopper` (password `saline1234`) and turn mobile data off.
3. Open the app (built with MIT App Inventor).

Test first without load: there is no top limit switch, so upward travel is limited only by `MAX_UP_STEPS`.
