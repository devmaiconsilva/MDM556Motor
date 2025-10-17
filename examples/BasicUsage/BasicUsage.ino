/*
  Basic Usage Example - MDM556Motor Library
  
  This example demonstrates the basic usage of the MDM556Motor library
  for controlling stepper motors with DM556 driver.
  
  Connections:
  - DM556 PUL- -> Pin 2
  - DM556 DIR- -> Pin 3  
  - DM556 ENA- -> Pin 4
  - DM556 PUL+, DIR+, ENA+ -> 5V
  - DM556 VCC -> 12V (or motor voltage)
  - DM556 GND -> GND
  
  Created by Maicon Silva
  Email: dev.maiconsilva@gmail.com
*/

#include "MDM556Motor.h"

// Pin definitions
#define PULSE_PIN 2
#define DIRECTION_PIN 3
#define ENABLE_PIN 4

// Create motor instance (200 steps per revolution)
MDM556Motor motor(PULSE_PIN, DIRECTION_PIN, ENABLE_PIN, 200);

void setup() {
    Serial.begin(115200);
    Serial.println("MDM556Motor Library - Basic Example");
    
    // Initialize motor
    motor.begin();
    motor.enable();
    
    // Configure clockwise direction (adjust for your system)
    motor.setClockWise(true);  // true = HIGH on DIR- = clockwise
    
    // Set speed
    motor.setRPM(100); // 100 RPM
    
    Serial.println("Motor initialized!");
    Serial.println("Commands:");
    Serial.println("1 - Move 200 steps forward");
    Serial.println("2 - Move 200 steps backward");
    Serial.println("3 - Go to position 0");
    Serial.println("4 - Go to position 1000");
    Serial.println("5 - Stop motor");
    Serial.println("6 - Show status");
}

void loop() {
    // REQUIRED: Run motor in main loop
    motor.run();
    
    // Process serial commands
    if (Serial.available()) {
        char command = Serial.read();
        
        switch (command) {
            case '1':
                Serial.println("Moving 200 steps forward...");
                motor.step(200);
                break;
                
            case '2':
                Serial.println("Moving 200 steps backward...");
                motor.step(-200);
                break;
                
            case '3':
                Serial.println("Going to position 0...");
                motor.moveToPosition(0);
                break;
                
            case '4':
                Serial.println("Going to position 1000...");
                motor.moveToPosition(1000);
                break;
                
            case '5':
                motor.stop();
                Serial.println("Motor stopped!");
                break;
                
            case '6':
                printStatus();
                break;
                
            default:
                if (command != '\n' && command != '\r') {
                    Serial.println("Invalid command!");
                }
                break;
        }
        
        // Clear serial buffer
        while (Serial.available()) {
            Serial.read();
        }
    }
}

void printStatus() {
    Serial.println("\n=== Motor Status ===");
    Serial.print("Current position: ");
    Serial.println(motor.getCurrentPosition());
    Serial.print("Current direction: ");
    Serial.println(motor.getCurrentDirection() ? "Forward" : "Backward");
    Serial.print("ClockWise config: ");
    Serial.println(motor.getClockWise() ? "true (HIGH = clockwise)" : "false (LOW = clockwise)");
    Serial.print("Pulse width: ");
    Serial.print(motor.getPulseWidth());
    Serial.println(" μs");
    Serial.print("Motor enabled: ");
    Serial.println(motor.isMotorEnabled() ? "Yes" : "No");
    Serial.print("Motor running: ");
    Serial.println(motor.isRunning() ? "Yes" : "No");
    Serial.print("Remaining steps: ");
    Serial.println(motor.getRemainingSteps());
    Serial.println("==================\n");
}
