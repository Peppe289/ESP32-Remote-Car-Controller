# ESP32 Remote Car Controller

This project allows you to control an RC car using an ESP32 and an L298M motor driver. The ESP32 creates a WiFi hotspot and receives commands via WebSocket to steer and drive the car.

## Features
- Control steering (Motor A) and traction (Motor B) remotely
- WiFi hotspot for direct connection
- WebSocket server for real-time commands
- Safety timeout to stop motors if connection is lost

## Hardware
- ESP32 development board
- L298M motor driver module
- RC car chassis with two DC motors (one for steering, one for traction)

## Wiring

### L298M Motor Driver

| L298M Pin      | Connects to ESP32 Pin | Function                |
|--------------- |----------------------|-------------------------|
| IN1 (Motor A)  | 27                   | Motor A direction 1     |
| IN2 (Motor A)  | 26                   | Motor A direction 2     |
| ENA (Motor A)  | 14                   | Motor A PWM (steering)  |
| IN3 (Motor B)  | 25                   | Motor B direction 1     |
| IN4 (Motor B)  | 33                   | Motor B direction 2     |
| ENB (Motor B)  | 32                   | Motor B PWM (traction)  |

**Note:**
- Motor A is used for steering (left/right)
- Motor B is used for traction (forward/backward)
- Install this WebSocket [Library](https://github.com/Links2004/arduinoWebSockets)

Connect the motors to the L298M outputs:
- Motor A: OUT1 and OUT2
- Motor B: OUT3 and OUT4

Power the L298M with a suitable battery for your motors (I used an 8V 8000mAh battery). Connect the ESP32 GND to the L298M GND. For the other pins, you can choose whether to power the L298M separately or from the ESP32. I suppose you already know how to use the L298M, right?

## Usage
1. Flash the provided `RemoteCarController.ino` code to your ESP32.
2. Power up the ESP32 and L298M.
3. Connect to the WiFi network `ESP32_Hotspot` (password: `12345678`).
4. Send WebSocket commands to the ESP32 at port 81. Example command: `A,128,1` (steering motor, speed 128, direction 1).


## Application

A dedicated Android application for this project is available here:  
[ESP32-WiFi-Car-Android on GitHub](https://github.com/Peppe289/ESP32-WiFi-Car-Android)

## Command Format

Messages sent over the WebSocket must follow this format:

`<motor>,<speed>,<direction>`
- `motor`: 'A' (steering) or 'B' (traction)
- `speed`: 0-255 (PWM value)
- `direction`: 1 (forward/right), -1 (backward/left), 0 (stop)

## Safety
If no command is received for 0.8 seconds, both motors are stopped automatically.
