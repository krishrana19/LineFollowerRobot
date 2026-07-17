# PID-Based Line Follower Robot

An autonomous **Line Follower Robot** built using an **Arduino Nano**, **TB6612FNG motor driver**, and a **5-channel TCRT5000 IR sensor array**. The robot follows a black line using a weighted-position PID algorithm and includes logic for sharp turns, junction handling, line-loss recovery, and finish-line detection.

---

## Features

- PID-based line following
- Weighted-position line detection using 5 IR sensors
- Sharp turn detection and handling
- Junction detection with configurable turn priority
- Lost-line recovery using previous direction memory
- Automatic finish-line detection and stopping
- PWM-based differential motor control

---

## Hardware Components

- Arduino Nano
- TB6612FNG Dual Motor Driver
- 5 × TCRT5000 IR Sensors
- 2 × 300 RPM DC Geared Motors
- Robot Chassis
- Battery Pack

---

## Software Overview

The robot continuously reads data from the five TCRT5000 sensors and calculates the line position using a weighted-average approach. A PID controller computes the correction required to keep the robot centered on the track by adjusting the speeds of the left and right motors.

Additional control logic is implemented to improve navigation:

- Detects and handles sharp turns
- Detects junctions and follows predefined turn priority
- Recovers when the line is lost using the last detected direction
- Detects the finish block and safely stops the robot

---

## Technologies Used

- Arduino C/C++
- Arduino IDE
- Arduino Nano
- TB6612FNG Motor Driver
- TCRT5000 IR Sensor

---

## Future Improvements

- Adjustable PID tuning through Serial Monitor
- Configurable junction priority
- Speed profiles for different track layouts
- Obstacle detection
- Encoder-based motor feedback

---

## Author

**Krish Rana**