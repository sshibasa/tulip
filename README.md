# Tulip: Servo-Controlled Light Reactor

A responsive, light-sensitive object that reacts to environmental changes using a servo motor and a photoresistor. The movement is smoothed via auto-calibration and filtering to provide fluid interaction.

## Visuals
![Tulip Animation](tulip.gif)
![Tulip Image](tulip.jpg)

## Hardware List
- **Microcontroller**: Arduino Uno (or compatible)
- **Actuator**: Servo Motor (connected to Pin 9)
- **Sensor**: Photoresistor (LDR) (connected to A0)
- **Resistor**: 10k Ohm (for voltage divider)
- **Power**: USB or external power supply
- **Other**: Breadboard and Jumper Wires

## Video
[Watch the Tulip in action](tulip.mov)

## How it Works
The system reads values from a photoresistor and applies auto-calibration to determine the light range of the environment. A smoothing filter (Exponential Moving Average) is applied to the raw sensor data before mapping it to a 0–180 degree range for the servo motor.

## Installation & Usage
This project is managed using **PlatformIO**.

1.  Clone the repository.
2.  Open the project in VS Code with the PlatformIO extension installed.
3.  Connect your Arduino board.
4.  Build and Upload the firmware.
