# Arduino Obstacle Avoiding Robot with Edge Detection and Rear Safety

## Overview

This project is a self-designed autonomous obstacle-avoiding robot built using Arduino. The robot navigates its environment by detecting obstacles, avoiding edges (such as table boundaries), and ensuring safety while moving backward.

It integrates multiple sensors and decision-making logic to operate without human intervention.

---

## Features

* Front obstacle detection using ultrasonic sensor
* Automatic path selection using servo-based scanning
* Edge detection using IR sensor to prevent falls
* Buzzer alert for obstacle detection (front and rear)
* Rear ultrasonic sensor for safe backward movement
* Collision prevention in both forward and reverse directions
* Adjustable motor speed for controlled movement

---

## Working Principle

1. The robot continuously measures distance using the front ultrasonic sensor
2. If an obstacle is detected:

   * The robot stops
   * Moves backward safely using rear sensor feedback
   * Scans left and right using the servo
   * Chooses the direction with more space
3. If an edge is detected:

   * The robot immediately stops
   * Moves backward
   * Turns away from the edge
4. The buzzer activates when an obstacle is detected either in front or at the rear

---

## Components Used

* Arduino Uno
* L298N Motor Driver
* DC Motors with wheels
* Ultrasonic Sensor (HC-SR04) ×2 (front and rear)
* IR Sensor (for edge detection)
* Servo Motor
* Buzzer
* Robot chassis and battery

---

## Pin Configuration

| Component               | Arduino Pin |
| ----------------------- | ----------- |
| Left Motor ENA          | 11          |
| Left Motor IN1          | 4           |
| Left Motor IN2          | 5           |
| Right Motor ENB         | 10          |
| Right Motor IN3         | 6           |
| Right Motor IN4         | 7           |
| IR Sensor               | 9           |
| Ultrasonic TRIG (Front) | 2           |
| Ultrasonic ECHO (Front) | 3           |
| Servo Motor             | 8           |
| Buzzer                  | 12          |
| Rear TRIG               | A0          |
| Rear ECHO               | A1          |

---

## How to Run

1. Connect all components according to the pin configuration
2. Upload the Arduino code using Arduino IDE
3. Power the robot using a battery pack
4. Place the robot on a flat surface and turn it on

---

## Logic Highlights

* Uses averaged distance readings for improved stability
* Implements multi-sample edge detection for reliability
* Includes non-blocking buzzer logic to maintain responsiveness
* Ensures continuous rear safety monitoring during reverse movement

---

## Future Improvements

* Replace delay-based logic with fully non-blocking control
* Implement smoother turning using advanced control algorithms
* Add wireless control (Bluetooth or WiFi)
* Integrate camera or AI-based object recognition

---

## Author

This project was developed independently as part of learning and exploring embedded systems and robotics.

---

## License

This project is open-source and available for educational use.
