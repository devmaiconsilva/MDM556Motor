/*
  Multiple Motors Example - MDM556Motor Library
  
  This example demonstrates how to control multiple stepper motors
  simultaneously using the MDM556Motor library.
  
  Connections Motor 1:
  - DM556 PUL- -> Pin 2
  - DM556 DIR- -> Pin 3  
  - DM556 ENA- -> Pin 4
  
  Connections Motor 2:
  - DM556 PUL- -> Pin 5
  - DM556 DIR- -> Pin 6  
  - DM556 ENA- -> Pin 7
  
  Created by Maicon Silva
  Email: dev.maiconsilva@gmail.com
*/

#include "MDM556Motor.h"

// Motor 1 pins
#define MOTOR1_PULSE_PIN 2
#define MOTOR1_DIRECTION_PIN 3
#define MOTOR1_ENABLE_PIN 4

// Motor 2 pins
#define MOTOR2_PULSE_PIN 5
#define MOTOR2_DIRECTION_PIN 6
#define MOTOR2_ENABLE_PIN 7

// Create motor instances
MDM556Motor motor1(MOTOR1_PULSE_PIN, MOTOR1_DIRECTION_PIN, MOTOR1_ENABLE_PIN, 200);
MDM556Motor motor2(MOTOR2_PULSE_PIN, MOTOR2_DIRECTION_PIN, MOTOR2_ENABLE_PIN, 200);

void setup() {
    Serial.begin(115200);
    Serial.println("MDM556Motor Library - Multiple Motors Example");
    
    // Initialize motors
    motor1.begin();
    motor2.begin();
    
    // Enable motors
    motor1.enable();
    motor2.enable();
    
    // Configure clockwise direction
    motor1.setClockWise(true);
    motor2.setClockWise(true);
    
    // Set different speeds
    motor1.setRPM(150); // Motor 1 faster
    motor2.setRPM(100); // Motor 2 slower
    
    Serial.println("Motors initialized!");
    Serial.println("Commands:");
    Serial.println("1 - Move motor 1 (200 steps)");
    Serial.println("2 - Move motor 2 (200 steps)");
    Serial.println("3 - Move both motors simultaneously");
    Serial.println("4 - Stop all motors");
    Serial.println("5 - Show status");
}

void loop() {
    // REQUIRED: Run both motors
    motor1.run();
    motor2.run();
    
    // Process serial commands
    if (Serial.available()) {
        char command = Serial.read();
        
        switch (command) {
            case '1':
                Serial.println("Moving motor 1 (200 steps)...");
                motor1.step(200);
                break;
                
            case '2':
                Serial.println("Moving motor 2 (200 steps)...");
                motor2.step(200);
                break;
                
            case '3':
                Serial.println("Moving both motors simultaneously...");
                motor1.step(300);
                motor2.step(-200);
                break;
                
            case '4':
                motor1.stop();
                motor2.stop();
                Serial.println("All motors stopped!");
                break;
                
            case '5':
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
    Serial.println("\n=== Motors Status ===");
    
    Serial.println("Motor 1:");
    Serial.print("  Position: ");
    Serial.println(motor1.getCurrentPosition());
    Serial.print("  Running: ");
    Serial.println(motor1.isRunning() ? "Yes" : "No");
    
    Serial.println("Motor 2:");
    Serial.print("  Position: ");
    Serial.println(motor2.getCurrentPosition());
    Serial.print("  Running: ");
    Serial.println(motor2.isRunning() ? "Yes" : "No");
    
    Serial.println("==================\n");
}
