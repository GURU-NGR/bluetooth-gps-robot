# Bluetooth GPS Robot

Arduino-based robot controlled via Bluetooth (HC-05) with GPS tracking.  
It sends its reference and relative position to a master device, while also responding to motor commands.

## Features
- Bluetooth communication with master device
- GPS module for real-world X/Y position tracking
- Motor driver (L298N) for robot movement
- Supports FORWARD, BACKWARD, LEFT, RIGHT, STOP commands

## Hardware Required
- Arduino UNO/Nano
- HC-05 Bluetooth Module
- GPS Module (e.g., Neo-6M)
- L298N Motor Driver
- 2 DC motors
- Power supply for motors
- Jumper wires

## Wiring
- **Bluetooth HC-05:** TX → D2, RX → D3
- **GPS Module:** TX → D4, RX → D1
- **Motors:** ENA → D5, IN1 → D7, IN2 → D8, ENB → D6, IN3 → D9, IN4 → D10

## Usage
1. Upload the code to Arduino.
2. Power the robot and Bluetooth module.
3. Connect the master device via Bluetooth.
4. Send motor commands as: `FORWARD,150`, `LEFT,120`, etc.
5. Receive reference and relative GPS positions in the format:  
   `Reference,X,Y` or `Change,ΔX,ΔY`

## License
MIT License
