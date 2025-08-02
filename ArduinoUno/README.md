# Arduino Dual Motor Control with L293D

This Arduino project demonstrates how to control two DC motors using the L293D motor driver IC. The project includes direction control and speed control demonstrations.

## 🎯 Project Features

- **Dual Motor Control**: Control two DC motors independently
- **Direction Control**: Change motor rotation direction
- **Speed Control**: PWM-based speed control with acceleration/deceleration
- **L293D Integration**: Proper motor driver implementation
- **Demo Sequence**: Automatic demonstration of all features

## 📋 Components Required

### Hardware Components
- **Arduino UNO** (or compatible board)
- **2x DC Motors** (5-12V, 100-500mA each)
- **L293D Motor Driver IC** (or L293D module)
- **Breadboard** and jumper wires
- **9V Battery** or power supply for motors
- **Diode** (1N4007) for motor protection (optional)

### Software Requirements
- Arduino IDE 1.8.x or later
- No additional libraries required

## 🔌 Circuit Diagram

```
Arduino UNO                    L293D Motor Driver
┌─────────────┐               ┌─────────────┐
│             │               │             │
│ Pin 3 ──────┼───────────────┤ ENB         │
│             │               │             │
│ Pin 4 ──────┼───────────────┤ IN4         │
│             │               │             │
│ Pin 5 ──────┼───────────────┤ IN3         │
│             │               │             │
│ Pin 7 ──────┼───────────────┤ IN2         │
│             │               │             │
│ Pin 8 ──────┼───────────────┤ IN1         │
│             │               │             │
│ Pin 9 ──────┼───────────────┤ ENA         │
│             │               │             │
│ GND ────────┼───────────────┤ GND         │
│             │               │             │
│ 5V ─────────┼───────────────┤ VCC         │
│             │               │             │
└─────────────┘               └─────────────┘
                                      │
                              ┌───────┴───────┐
                              │               │
                              │ Motor A & B   │
                              │               │
                              └───────────────┘
```

## 🔧 Pin Connections

| Arduino Pin | L293D Pin | Description |
|-------------|-----------|-------------|
| Pin 3 | ENB | Motor B Enable (PWM) |
| Pin 4 | IN4 | Motor B Direction 2 |
| Pin 5 | IN3 | Motor B Direction 1 |
| Pin 7 | IN2 | Motor A Direction 2 |
| Pin 8 | IN1 | Motor A Direction 1 |
| Pin 9 | ENA | Motor A Enable (PWM) |
| 5V | VCC | Power supply |
| GND | GND | Ground connection |

### Motor Connections
- **Motor A**: Connect to OUT1 and OUT2
- **Motor B**: Connect to OUT3 and OUT4
- **Power**: Connect external power supply (9V) to VCC2

## 🚀 Setup Instructions

### 1. Hardware Setup
1. **Connect Arduino to L293D**:
   - Arduino Pin 3 → L293D ENB
   - Arduino Pin 4 → L293D IN4
   - Arduino Pin 5 → L293D IN3
   - Arduino Pin 7 → L293D IN2
   - Arduino Pin 8 → L293D IN1
   - Arduino Pin 9 → L293D ENA
   - Arduino 5V → L293D VCC
   - Arduino GND → L293D GND

2. **Connect Motors**:
   - Motor A terminals → L293D OUT1 and OUT2
   - Motor B terminals → L293D OUT3 and OUT4

3. **Power Supply**:
   - Connect 9V battery or power supply to L293D VCC2
   - Connect power supply ground to L293D GND

### 2. Software Setup
1. **Open Arduino IDE**
2. **Load the sketch**: `ArduinoUno.ino`
3. **Select board**: Tools → Board → Arduino UNO
4. **Select port**: Tools → Port → (your Arduino port)
5. **Upload the code**

## 📊 Expected Behavior

The program runs in a continuous loop with two main demonstrations:

### 1. Direction Control Demo (2 seconds each):
- ✅ **Forward**: Both motors spin forward for 2 seconds
- ✅ **Reverse**: Both motors spin backward for 2 seconds
- ✅ **Stop**: Motors stop for 1 second

### 2. Speed Control Demo:
- ✅ **Acceleration**: Motors gradually speed up from 0 to full speed
- ✅ **Deceleration**: Motors gradually slow down from full speed to 0
- ✅ **Stop**: Motors stop for 1 second

## 🔧 Troubleshooting

### Common Issues:

1. **Motors not spinning**:
   - Check L293D connections
   - Verify external power supply
   - Ensure motor terminals are properly connected

2. **Motors spinning in wrong direction**:
   - Swap motor terminal connections
   - Check IN1/IN2 and IN3/IN4 connections

3. **Motors spinning at wrong speed**:
   - Check ENA and ENB connections
   - Verify PWM pins (3 and 9)

4. **L293D getting hot**:
   - Check for short circuits
   - Ensure proper power supply voltage
   - Add heat sink if needed

## 🎛️ Customization Options

### Motor Speed
Modify the speed control loops:
```cpp
// Faster acceleration
for (int i = 0; i < 256; i++) {
  analogWrite(enA, i);
  analogWrite(enB, i);
  delay(10);  // Faster (was 20)
}
```

### Direction Control
Change motor directions:
```cpp
// Motor A forward, Motor B backward
digitalWrite(in1, HIGH);
digitalWrite(in2, LOW);
digitalWrite(in3, LOW);
digitalWrite(in4, HIGH);
```

### Timing
Adjust demo timing:
```cpp
delay(1000);  // Change from 2000ms to 1000ms
```

## 📚 Learning Objectives

This project teaches:
- **Dual Motor Control** with L293D driver
- **PWM (Pulse Width Modulation)** for speed control
- **Direction Control** using H-bridge configuration
- **Acceleration/Deceleration** programming
- **Motor Driver** integration and wiring
- **Sequential Programming** with delays

## 🔗 Related Projects

- **Robot Car**: Add wheels and chassis for movement
- **Variable Speed**: Add potentiometer for manual speed control
- **Remote Control**: Use IR sensor or Bluetooth module
- **Line Following**: Add IR sensors for autonomous navigation
- **Obstacle Avoidance**: Add ultrasonic sensor

## 📄 License

This project is licensed under the MIT License - see the LICENSE file for details.

## 🤝 Contributing

Feel free to submit issues, feature requests, or pull requests to improve this project!