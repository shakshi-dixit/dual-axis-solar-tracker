# Dual Axis Solar Tracker

An embedded systems project that automatically tracks the sun using a dual axis solar panel setup, built with Arduino.

## Components
- Arduino
- LDR (light dependent resistor) sensors
- Servo motors
- I2C LCD display
- Solar panel

## How it works
The LDR sensors measure light from different directions. The Arduino compares their readings and moves the servo motors to turn the panel toward the brightest light, along both the horizontal and vertical axes. The I2C LCD shows the live status.

## Code
dual_axis_solar_tracker.ino
