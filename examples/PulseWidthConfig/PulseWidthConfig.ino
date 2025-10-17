/*
  Pulse Width Configuration Example - MDM556Motor Library
  
  This example demonstrates how to configure the pulse width
  to optimize performance with different drivers and motors.
  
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
    Serial.println("MDM556Motor Library - Pulse Width Configuration");
    
    motor.begin();
    motor.enable();
    motor.setRPM(60); // Slow speed for observation
    
    Serial.println("Default pulse width: 5μs");
    Serial.println("DM556 minimum: 2.5μs");
    Serial.println("Recommended: 3-10μs");
    Serial.println();
    
    Serial.println("Commands:");
    Serial.println("1 - Test with default width (5μs)");
    Serial.println("2 - Test with minimum width (3μs)");
    Serial.println("3 - Test with larger width (10μs)");
    Serial.println("4 - Configure custom width");
    Serial.println("5 - Show current configuration");
}

void loop() {
    motor.run();
    
    if (Serial.available()) {
        char cmd = Serial.read();
        
        switch (cmd) {
            case '1':
                testPulseWidth(5, "Default (5μs)");
                break;
                
            case '2':
                testPulseWidth(3, "Minimum (3μs)");
                break;
                
            case '3':
                testPulseWidth(10, "Larger (10μs)");
                break;
                
            case '4':
                configureCustomPulseWidth();
                break;
                
            case '5':
                Serial.print("Current pulse width: ");
                Serial.print(motor.getPulseWidth());
                Serial.println(" μs");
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

void testPulseWidth(uint8_t width, const char* description) {
    Serial.print("Testing ");
    Serial.print(description);
    Serial.print(" (");
    Serial.print(width);
    Serial.println("μs)...");
    
    motor.setPulseWidth(width);
    
    Serial.println("Moving 50 steps forward:");
    motor.step(50);
    delay(3000);
    
    Serial.println("Moving 50 steps backward:");
    motor.step(-50);
    delay(3000);
    
    Serial.println("Test completed!");
    Serial.println();
}

void configureCustomPulseWidth() {
    Serial.print("Current width: ");
    Serial.print(motor.getPulseWidth());
    Serial.println(" μs");
    Serial.println("Enter new width (3-255 μs):");
    
    while (!Serial.available()) {
        motor.run();
    }
    
    int width = Serial.parseInt();
    
    if (width >= 3 && width <= 255) {
        motor.setPulseWidth(width);
        Serial.print("Width configured to: ");
        Serial.print(motor.getPulseWidth());
        Serial.println(" μs");
        
        Serial.println("Testing new configuration...");
        motor.step(25);
        delay(2000);
        motor.step(-25);
    } else {
        Serial.println("Invalid value! Use between 3 and 255 μs");
    }
}
