/*
  Clockwise Configuration Example - MDM556Motor Library
  
  This example demonstrates how to configure the clockwise direction
  for your specific motor and wiring setup.
  
  Connections:
  - DM556 PUL- -> Pin 2
  - DM556 DIR- -> Pin 3  
  - DM556 ENA- -> Pin 4
  - DM556 PUL+, DIR+, ENA+ -> 5V
  
  Created by Maicon Silva
  Email: dev.maiconsilva@gmail.com
*/

#include "MDM556Motor.h"

#define PULSE_PIN 2
#define DIRECTION_PIN 3
#define ENABLE_PIN 4

MDM556Motor motor(PULSE_PIN, DIRECTION_PIN, ENABLE_PIN, 200);

void setup() {
    Serial.begin(115200);
    Serial.println("MDM556Motor Library - Clockwise Configuration");
    
    motor.begin();
    motor.enable();
    motor.setRPM(60); // Slow speed for observation
    
    Serial.println("IMPORTANT: Configure clockwise direction for your system!");
    Serial.println("clockWise = true  → HIGH on DIR- = clockwise");
    Serial.println("clockWise = false → LOW on DIR- = clockwise");
    Serial.println();
    
    // Set initial configuration (adjust for your system!)
    motor.setClockWise(true); // Change to false if needed
    
    Serial.println("Commands:");
    Serial.println("1 - Test forward movement (should be clockwise)");
    Serial.println("2 - Test backward movement (should be counter-clockwise)");
    Serial.println("3 - Toggle clockWise configuration");
    Serial.println("4 - Show current configuration");
}

void loop() {
    motor.run();
    
    if (Serial.available()) {
        char cmd = Serial.read();
        
        switch (cmd) {
            case '1':
                Serial.println("Moving forward (should be clockwise)...");
                motor.step(100);
                break;
                
            case '2':
                Serial.println("Moving backward (should be counter-clockwise)...");
                motor.step(-100);
                break;
                
            case '3':
                bool currentClockWise = motor.getClockWise();
                motor.setClockWise(!currentClockWise);
                Serial.print("clockWise changed to: ");
                Serial.println(motor.getClockWise() ? "true" : "false");
                break;
                
            case '4':
                Serial.print("Current configuration: clockWise = ");
                Serial.println(motor.getClockWise() ? "true (HIGH = clockwise)" : "false (LOW = clockwise)");
                break;
                
            default:
                if (cmd != '\n' && cmd != '\r') {
                    Serial.println("Invalid command!");
                }
                break;
        }
        
        while (Serial.available()) {
            Serial.read();
        }
    }
}
