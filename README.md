# MDM556Motor - Stepper Motor Control Library for DM556 Driver

[![Version](https://img.shields.io/badge/version-1.0.0-blue.svg)](https://github.com/devmaiconsilva/MDM556Motor)
[![License](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-Arduino%20%7C%20ESP32-orange.svg)](https://platformio.org/)

A complete and optimized library for controlling stepper motors using the DM556 driver on Arduino/ESP32. Developed for CNC, robotics, and industrial automation applications.

## 🚀 Features

- ✅ **Non-blocking control** - Allows multitasking in main loop
- ✅ **Multiple operation modes** - Simple movement, positioning, directional pulses
- ✅ **Acceleration/deceleration system** - Smooth and precise movements
- ✅ **Speed control** - Support for RPM and steps per second
- ✅ **Microstepping** - Support for different configurations (1/1 to 1/16)
- ✅ **Precise timing** - Uses `micros()` for precise timing control
- ✅ **Optimized pulses** - Pulse width of 5μs (compatible with DM556)
- ✅ **Multiple motors** - Support for simultaneous control of multiple motors
- ✅ **Calibration functions** - Position reset and definition
- ✅ **Complete diagnostics** - Speed and status monitoring
- ✅ **Clockwise configuration** - Configurable clockwise direction
- ✅ **Adjustable pulse width** - Optimizable pulse width for different applications

## 📋 Requirements

- Arduino IDE 1.8+ or PlatformIO
- Compatible microcontroller (ESP32, Arduino Uno, Mega, etc.)
- DM556 stepper driver
- Bipolar stepper motor

## 🔌 Connections

### Driver DM556 → Microcontroller
+-------+-----------------+------------------+
| DM556 | Microcontroller | Description      |
+-------+-----------------+------------------+
| PUL+  | 3.3/5V          | Pulse power      |
+-------+-----------------+------------------+
| PUL-  | Digital pin     | Pulse signal     |
+-------+-----------------+------------------+
| DIR+  | 3.3/5V          | Direction power  |
+-------+-----------------+------------------+
| DIR-  | Digital pin     | Direction signal |
+-------+-----------------+------------------+
| ENA+  | 3.3/5V          | Enable power     |
+-------+-----------------+------------------+
| ENA-  | Digital pin     | Enable signal    |
+-------+-----------------+------------------+
| VCC   | 12-42V          | Main power       |
+-------+-----------------+------------------+
| GND   | GND             | Ground           |
+-------+-----------------+------------------+

### ESP32 Connection Example

```cpp
// Pin configuration
#define PULSE_PIN 2      // GPIO2
#define DIRECTION_PIN 3  // GPIO3
#define ENABLE_PIN 4     // GPIO4
```

## 📦 Installation

### Method 1: PlatformIO (Recommended)

1. Copy files to your project folder:
   ```
   src/
   ├── MDM556Motor.h
   └── MDM556Motor.cpp
   ```

2. Include in your code:
   ```cpp
   #include "MDM556Motor.h"
   ```

### Method 2: Arduino IDE

1. Create a `MDM556Motor` folder in the `libraries` folder
2. Copy `MDM556Motor.h` and `MDM556Motor.cpp` files
3. Restart Arduino IDE

## 🎯 Basic Usage

### Minimal Example

```cpp
#include "MDM556Motor.h"

// Pin configuration
#define PULSE_PIN 2
#define DIRECTION_PIN 3
#define ENABLE_PIN 4

// Create motor instance
MDM556Motor motor(PULSE_PIN, DIRECTION_PIN, ENABLE_PIN, 200);

void setup() {
    // Initialize motor
    motor.begin();
    motor.enable();
    
    // Configure clockwise direction (adjust for your system)
    motor.setClockWise(true);  // true = HIGH on DIR- = clockwise
                              // false = LOW on DIR- = clockwise
    
    // Set speed
    motor.setRPM(100); // 100 RPM
}

void loop() {
    // REQUIRED: Run motor in main loop
    motor.run();
    
    // Your other code here...
}
```

### Complete Example

```cpp
#include "MDM556Motor.h"

#define PULSE_PIN 2
#define DIRECTION_PIN 3
#define ENABLE_PIN 4

MDM556Motor motor(PULSE_PIN, DIRECTION_PIN, ENABLE_PIN, 200);

void setup() {
    Serial.begin(115200);
    
    motor.begin();
    motor.enable();
    
    // Configure speed and acceleration
    motor.setRPM(150);
    motor.setAcceleration(2000); // 2000 steps/s²
    motor.setMaxSpeed(3000);      // 3000 steps/s maximum
    
    Serial.println("Motor initialized!");
}

void loop() {
    motor.run(); // Required!
    
    // Movement example
    if (Serial.available()) {
        char cmd = Serial.read();
        
        switch (cmd) {
            case '1':
                motor.step(200); // Move 200 steps
                break;
            case '2':
                motor.moveToPosition(1000); // Go to position 1000
                break;
            case '3':
                motor.moveWithAcceleration(500); // Movement with acceleration
                break;
            case 's':
                motor.stop(); // Stop
                break;
        }
    }
}
```

### ⚠️ Clockwise Direction Configuration

The `clockWise` variable allows you to define which signal corresponds to clockwise direction in your system:

```cpp
// Option 1: HIGH on DIR- = clockwise (default)
motor.setClockWise(true);

// Option 2: LOW on DIR- = clockwise
motor.setClockWise(false);
```

**How to determine the correct configuration:**
1. Execute a forward movement: `motor.step(100)`
2. Observe if the motor rotates clockwise
3. If it doesn't rotate in the correct direction, change: `motor.setClockWise(false)`
4. Test again until you find the correct configuration

### ⚙️ Pulse Width Configuration

The pulse width can be adjusted to optimize performance with different drivers and motors:

```cpp
// Configure pulse width (default: 5μs)
motor.setPulseWidth(5);   // 5 microseconds
motor.setPulseWidth(10);  // 10 microseconds
motor.setPulseWidth(3);   // Minimum safe (3μs)
```

**Specifications:**
- **DM556 minimum**: 2.5μs
- **Safe minimum**: 3μs
- **Default**: 5μs
- **Recommended**: 3-10μs
- **Maximum**: 255μs

**When to adjust:**
- Motor doesn't respond → Increase width
- Irregular movement → Increase width
- Maximum speed → Decrease width (with care)

## 📚 API Reference

### Constructor

```cpp
MDM556Motor(uint8_t pulsePin, uint8_t directionPin, uint8_t enablePin, uint16_t stepsPerRev = 200)
```

**Parameters:**
- `pulsePin` - Pin for pulse signal
- `directionPin` - Pin for direction signal
- `enablePin` - Pin for enable signal
- `stepsPerRev` - Steps per revolution (default: 200)

### Initialization Methods

#### `void begin()`
Configures pins as output and sets initial states.

#### `void enable()`
Enables the motor (activates the driver).

#### `void disable()`
Disables the motor (deactivates the driver).

### Movement Methods

#### `void step(int steps)`
Moves a specific number of steps.

**Parameters:**
- `steps` - Number of steps (positive = forward, negative = backward)

#### `void moveToPosition(uint32_t position)`
Moves to an absolute position.

**Parameters:**
- `position` - Target position in steps

#### `void moveRelative(int32_t steps)`
Moves relative to current position.

**Parameters:**
- `steps` - Steps relative to current position

#### `void moveWithAcceleration(int32_t steps)`
Moves with smooth acceleration/deceleration.

**Parameters:**
- `steps` - Number of steps with acceleration

#### `void moveToPositionWithAcceleration(uint32_t position)`
Moves to position with acceleration/deceleration.

**Parameters:**
- `position` - Target position with acceleration

### Directional Pulse Methods

#### `void pulseForward(uint32_t pulseCount)`
Generates pulses only in clockwise direction.

**Parameters:**
- `pulseCount` - Number of pulses

#### `void pulseReverse(uint32_t pulseCount)`
Generates pulses only in counter-clockwise direction.

**Parameters:**
- `pulseCount` - Number of pulses

#### `void pulseAlternating(uint32_t pulseCount, uint32_t forwardPulses, uint32_t reversePulses)`
Generates alternating pulses between directions.

**Parameters:**
- `pulseCount` - Total pulses
- `forwardPulses` - Forward pulses
- `reversePulses` - Reverse pulses

### Speed Control Methods

#### `void setSpeed(uint32_t stepsPerSecond)`
Sets speed in steps per second.

**Parameters:**
- `stepsPerSecond` - Speed in steps/s

#### `void setRPM(uint16_t rpm)`
Sets speed in RPM.

**Parameters:**
- `rpm` - Rotations per minute

#### `void setAcceleration(uint32_t stepsPerSecondPerSecond)`
Sets acceleration.

**Parameters:**
- `stepsPerSecondPerSecond` - Acceleration in steps/s²

#### `void setMaxSpeed(uint32_t stepsPerSecond)`
Sets maximum speed.

**Parameters:**
- `stepsPerSecond` - Maximum speed in steps/s

### State Control Methods

#### `void stop()`
Stops the motor immediately.

#### `bool isRunning()`
Checks if the motor is moving.

**Returns:** `true` if moving, `false` otherwise.

#### `void setDirection(bool direction)`
Sets the motor direction.

**Parameters:**
- `direction` - `true` for forward, `false` for backward

#### `void toggleDirection()`
Toggles the current direction.

### Information Methods

#### `uint32_t getCurrentPosition()`
Returns current position.

**Returns:** Current position in steps.

#### `bool isMotorEnabled()`
Checks if the motor is enabled.

**Returns:** `true` if enabled, `false` otherwise.

#### `bool getCurrentDirection()`
Returns current direction.

**Returns:** `true` for forward, `false` for backward.

#### `int32_t getRemainingSteps()`
Returns remaining steps in current movement.

**Returns:** Number of remaining steps.

#### `uint32_t getCurrentSpeed()`
Returns current speed.

**Returns:** Current speed in steps/s.

#### `uint32_t getMaxSpeed()`
Returns configured maximum speed.

**Returns:** Maximum speed in steps/s.

#### `uint32_t getStepsPerRevolution()`
Returns steps per revolution.

**Returns:** Steps per revolution.

### Calibration Methods

#### `void resetPosition()`
Zeros the current position.

#### `void setPosition(uint32_t position)`
Sets the current position.

**Parameters:**
- `position` - New position in steps

#### `void setMicrostepping(uint8_t microsteps)`
Configures microstepping.

**Parameters:**
- `microsteps` - Microstepping factor (1, 2, 4, 8, 16)

### Clockwise Configuration Methods

#### `void setClockWise(bool clockwise)`
Defines which signal corresponds to clockwise direction.

**Parameters:**
- `clockwise` - `true` for HIGH = clockwise, `false` for LOW = clockwise

#### `bool getClockWise()`
Returns current clockwise configuration.

**Returns:** Current clockwise configuration.

#### `void setClockWiseDirection(bool clockwise)`
Alias for setClockWise().

### Pulse Width Configuration Methods

#### `void setPulseWidth(uint8_t widthMicros)`
Sets pulse width in microseconds.

**Parameters:**
- `widthMicros` - Pulse width in microseconds

#### `uint8_t getPulseWidth()`
Returns current pulse width.

**Returns:** Current pulse width in microseconds.

### Main Method

#### `void run()`
**REQUIRED** - Must be called in main loop to execute the motor.

## ⚙️ DM556 Driver Configuration

### Microstepping

Configure jumpers on DM556:

| MS1 | MS2 | MS3 | Resolution | Steps/Rev (200 base) |
|-----|-----|-----|------------|---------------------|
| 0   | 0   | 0   | 1/1        | 200                 |
| 1   | 0   | 0   | 1/2        | 400                 |
| 0   | 1   | 0   | 1/4        | 800                 |
| 1   | 1   | 0   | 1/8        | 1600                |
| 1   | 1   | 1   | 1/16       | 3200                |

### Current Adjustment

1. Disconnect the motor
2. Measure voltage between GND and potentiometer
3. Adjust to: `Vref = Desired_current × 0.8`
4. Example: For 2A → Vref = 1.6V

## 🎮 Usage Examples

### Basic Control

```cpp
// Move 200 steps forward
motor.step(200);

// Move 200 steps backward
motor.step(-200);

// Go to position 1000
motor.moveToPosition(1000);

// Stop motor
motor.stop();
```

### Control with Acceleration

```cpp
// Configure acceleration
motor.setAcceleration(2000); // 2000 steps/s²
motor.setMaxSpeed(3000);     // 3000 steps/s maximum

// Movement with acceleration
motor.moveWithAcceleration(500);
```

### Speed Control

```cpp
// Set speed in RPM
motor.setRPM(150);

// Set speed in steps/s
motor.setSpeed(2000);

// Check current speed
uint32_t currentSpeed = motor.getCurrentSpeed();
```

### Multiple Motors

```cpp
// Create instances
MDM556Motor motor1(2, 3, 4, 200);
MDM556Motor motor2(5, 6, 7, 200);

void loop() {
    // Run both motors
    motor1.run();
    motor2.run();
    
    // Control independently
    motor1.step(100);
    motor2.step(-50);
}
```

## 🔧 Troubleshooting

### Common Problems

#### Motor doesn't move
- ✅ Check power connections
- ✅ Check if ENABLE is LOW
- ✅ Check motor current configuration
- ✅ Check if `motor.run()` is being called

#### Irregular movement
- ✅ Check signal connections
- ✅ Adjust motor current
- ✅ Check electrical interference
- ✅ Use shielded cables

#### Step loss
- ✅ Reduce maximum speed
- ✅ Increase motor current
- ✅ Check mechanical load
- ✅ Use smoother acceleration

#### Excessive noise
- ✅ Adjust current to ideal value
- ✅ Check microstepping
- ✅ Check mechanical resonance
- ✅ Use dampers if necessary

### Status Monitoring

```cpp
void printMotorStatus() {
    Serial.println("=== Motor Status ===");
    Serial.print("Current position: ");
    Serial.println(motor.getCurrentPosition());
    Serial.print("In movement: ");
    Serial.println(motor.isRunning() ? "Yes" : "No");
    Serial.print("Remaining steps: ");
    Serial.println(motor.getRemainingSteps());
    Serial.print("Current speed: ");
    Serial.println(motor.getCurrentSpeed());
}
```

## 📊 Technical Specifications

### Performance Limitations
- **Maximum speed**: Limited by microcontroller capability
- **Timing precision**: ±1μs (based on `micros()`)
- **Maximum pulse frequency**: ~100kHz (ESP32)
- **Command latency**: <1ms

### Memory Usage
- **RAM**: ~200 bytes per instance
- **Flash**: ~8KB (complete library)
- **Stack**: ~1KB per movement function

### Compatibility
- ✅ ESP32 (Recommended)
- ✅ ESP8266
- ✅ Arduino Uno/Nano
- ✅ Arduino Mega
- ✅ Arduino Due
- ✅ Teensy 3.x/4.x

## 🚀 Applications

### CNC
```cpp
// Configuration for CNC
#define STEPS_PER_MM 80
motor.setMaxSpeed(MAX_SPEED_MM_S * STEPS_PER_MM);
motor.setAcceleration(ACCELERATION_MM_S2 * STEPS_PER_MM);
```

### Robotics
```cpp
// Configuration for robotics
motor.setRPM(60);  // 1 RPM for slow movement
motor.setAcceleration(500);  // Smooth acceleration
```

### Industrial Automation
```cpp
// Configuration for automation
motor.setMaxSpeed(3000);  // High speed
motor.setAcceleration(5000);  // Fast acceleration
```

## 📝 Changelog

### v1.0.0
- ✅ Initial implementation
- ✅ Basic movement control
- ✅ Acceleration/deceleration system
- ✅ Multiple operation modes
- ✅ Microstepping support
- ✅ Clockwise configuration
- ✅ Adjustable pulse width
- ✅ Complete diagnostics

### Future Features
- [ ] Encoder feedback support
- [ ] Torque control
- [ ] Backlash compensation
- [ ] I2C/SPI interface
- [ ] Multiple drivers cascade support

## 🤝 Contributing

Contributions are welcome! To contribute:

1. Fork the project
2. Create a branch for your feature (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 👨‍💻 Developer

**Maicon Silva**  
Email: dev.maiconsilva@gmail.com

## 🙏 Acknowledgments

- Arduino Community
- ESP32 Community
- PlatformIO Developers
- All contributors and testers

---

⭐ **If this library was useful to you, consider giving it a star on GitHub!**