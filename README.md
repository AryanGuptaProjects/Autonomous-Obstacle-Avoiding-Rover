# Obstacle Avoiding Rover using Arduino

## Overview

This project is an **Arduino-based autonomous obstacle avoiding rover** that uses:

* **Ultrasonic Sensor (HC-SR04)** for distance measurement
* **Servo Motor** for scanning left and right directions
* **DC Motors** for movement control

The rover continuously checks the distance in front of it.
If an obstacle is detected, it stops, scans both sides, and automatically chooses the best direction to move.

---

# Features

* Autonomous obstacle detection
* Intelligent path selection
* Left and right scanning using servo motor
* Random direction selection when both paths are open
* Stops when no path is available
* Real-time distance monitoring via Serial Monitor

---

# Components Required

| Component                 | Quantity    |
| ------------------------- | ----------- |
| Arduino UNO/Nano          | 1           |
| HC-SR04 Ultrasonic Sensor | 1           |
| Servo Motor (SG90)        | 1           |
| DC Motors                 | 2           |
| Motor Driver Module       | 1           |
| Rover Chassis             | 1           |
| Battery Pack              | 1           |
| Jumper Wires              | As required |

---

# Pin Configuration

| Arduino Pin | Connected Component    |
| ----------- | ---------------------- |
| 9           | Ultrasonic Trigger Pin |
| 10          | Ultrasonic Echo Pin    |
| 11          | Servo Signal Pin       |
| 4           | Right Motor Control    |
| 5           | Left Motor Control     |

---

# Working Principle

## 1. Forward Movement

The rover continuously measures the front distance using the ultrasonic sensor.

* If distance > 30 cm:

  * Rover moves forward

---

## 2. Obstacle Detection

When an obstacle is detected within 30 cm:

* Rover stops
* Servo rotates left and measures distance
* Servo rotates right and measures distance
* Servo returns to center position

---

## 3. Decision Making

### Case 1: Both Sides Blocked

If both left and right distances are less than 40 cm:

* Rover stops
* Displays:

  ```
  No path available
  ```

---

### Case 2: Both Sides Open

If both sides are clear:

* Rover randomly selects:

  * Left turn
  * Right turn

---

### Case 3: One Side More Open

* Rover chooses the side with greater distance

---

# Functions Used

## `ReadDistance()`

Measures distance using the HC-SR04 ultrasonic sensor.

### Formula Used

```cpp id="q9w8cp"
distance = duration * 0.034 / 2;
```

Where:

* `duration` = Echo pulse time
* `0.034 cm/us` = Speed of sound

---

## `MoveForward()`

Moves both motors forward.

---

## `StopRover()`

Stops all motors.

---

## `TurnLeft()`

Turns the rover left by stopping the right motor and moving the left motor.

---

## `TurnRight()`

Turns the rover right by stopping the left motor and moving the right motor.

---

# Serial Monitor Output Example

```text id="y7n2mk"
Front Distance: 65
Front Distance: 42
Front Distance: 20

Left Distance: 55
Right Distance: 18
```

---

# How to Upload

1. Open Arduino IDE
2. Connect Arduino board
3. Install Servo library (already included in Arduino IDE)
4. Copy and paste the code
5. Select correct board and COM port
6. Upload the sketch

---

# Author

Developed as an Arduino obstacle avoiding rover project using ultrasonic sensing and autonomous navigation.

---
