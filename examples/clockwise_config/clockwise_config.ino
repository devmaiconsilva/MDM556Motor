/*
  Exemplo: Configuração de Sentido Horário
  
  Este exemplo demonstra como usar a variável clockWise para definir
  qual sinal corresponde ao sentido horário do seu sistema.
  
  Conexões:
  - DM556 PUL- -> Pino 2
  - DM556 DIR- -> Pino 3  
  - DM556 ENA- -> Pino 4
  - DM556 PUL+, DIR+, ENA+ -> 5V
*/

#include "MDM556Motor.h"

#define PULSE_PIN 2
#define DIRECTION_PIN 3
#define ENABLE_PIN 4

MDM556Motor motor(PULSE_PIN, DIRECTION_PIN, ENABLE_PIN, 200);

void setup() {
    Serial.begin(115200);
    Serial.println("=== Exemplo: Configuração de Sentido Horário ===");
    
    motor.begin();
    motor.enable();
    motor.setRPM(60); // Velocidade baixa para observação
    
    Serial.println("IMPORTANTE: Configure o sentido horário conforme seu sistema!");
    Serial.println("clockWise = true  → HIGH no DIR- = sentido horário");
    Serial.println("clockWise = false → LOW no DIR- = sentido horário");
    Serial.println();
    
    // Configurar sentido horário (AJUSTE CONFORME SEU SISTEMA!)
    motor.setClockWise(true); // Mude para false se necessário
    
    Serial.println("Comandos:");
    Serial.println("1 - Testar movimento para frente (deveria ser horário)");
    Serial.println("2 - Testar movimento para trás (deveria ser anti-horário)");
    Serial.println("3 - Alternar configuração clockWise");
    Serial.println("4 - Mostrar configuração atual");
    Serial.println("5 - Teste completo de direções");
}

void loop() {
    motor.run();
    
    if (Serial.available()) {
        char cmd = Serial.read();
        
        switch (cmd) {
            case '1':
                Serial.println("Movendo para frente (deveria ser sentido horário)...");
                motor.step(100);
                break;
                
            case '2':
                Serial.println("Movendo para trás (deveria ser sentido anti-horário)...");
                motor.step(-100);
                break;
                
            case '3':
                bool currentClockWise = motor.getClockWise();
                motor.setClockWise(!currentClockWise);
                Serial.print("clockWise alterado para: ");
                Serial.println(motor.getClockWise() ? "true" : "false");
                break;
                
            case '4':
                Serial.print("Configuração atual: clockWise = ");
                Serial.println(motor.getClockWise() ? "true (HIGH = horário)" : "false (LOW = horário)");
                break;
                
            case '5':
                testDirections();
                break;
                
            default:
                if (cmd != '\n' && cmd != '\r') {
                    Serial.println("Comando inválido!");
                }
                break;
        }
        
        while (Serial.available()) {
            Serial.read();
        }
    }
}

void testDirections() {
    Serial.println("\n=== Teste Completo de Direções ===");
    
    Serial.print("Configuração atual: clockWise = ");
    Serial.println(motor.getClockWise() ? "true" : "false");
    
    Serial.println("1. Movendo para frente (100 steps)...");
    motor.step(100);
    delay(3000);
    
    Serial.println("2. Movendo para trás (100 steps)...");
    motor.step(-100);
    delay(3000);
    
    Serial.println("3. Alternando configuração clockWise...");
    motor.setClockWise(!motor.getClockWise());
    Serial.print("Nova configuração: clockWise = ");
    Serial.println(motor.getClockWise() ? "true" : "false");
    
    Serial.println("4. Movendo para frente novamente (100 steps)...");
    motor.step(100);
    delay(3000);
    
    Serial.println("5. Movendo para trás novamente (100 steps)...");
    motor.step(-100);
    delay(3000);
    
    Serial.println("Teste concluído!");
    Serial.println("Observe se o sentido mudou após alterar clockWise");
    Serial.println("===============================\n");
}
