/*
  Exemplo Avançado: Controle de Múltiplos Motores
  
  Este exemplo demonstra como controlar múltiplos motores de passo
  simultaneamente usando a biblioteca MDM556Motor.
  
  Conexões Motor 1:
  - DM556 PUL- -> Pino 2
  - DM556 DIR- -> Pino 3  
  - DM556 ENA- -> Pino 4
  
  Conexões Motor 2:
  - DM556 PUL- -> Pino 5
  - DM556 DIR- -> Pino 6  
  - DM556 ENA- -> Pino 7
*/

#include "MDM556Motor.h"

// Configuração dos pinos Motor 1
#define MOTOR1_PULSE_PIN 2
#define MOTOR1_DIRECTION_PIN 3
#define MOTOR1_ENABLE_PIN 4

// Configuração dos pinos Motor 2
#define MOTOR2_PULSE_PIN 5
#define MOTOR2_DIRECTION_PIN 6
#define MOTOR2_ENABLE_PIN 7

// Criar instâncias dos motores
MDM556Motor motor1(MOTOR1_PULSE_PIN, MOTOR1_DIRECTION_PIN, MOTOR1_ENABLE_PIN, 200);
MDM556Motor motor2(MOTOR2_PULSE_PIN, MOTOR2_DIRECTION_PIN, MOTOR2_ENABLE_PIN, 200);

// Variáveis para controle de sequência
bool sequenceRunning = false;
unsigned long sequenceStartTime = 0;
int currentSequence = 0;

void setup() {
    Serial.begin(115200);
    Serial.println("=== Exemplo Múltiplos Motores ===");
    
    // Inicializar os motores
    motor1.begin();
    motor2.begin();
    
    // Habilitar os motores
    motor1.enable();
    motor2.enable();
    
    // Configurar velocidades diferentes
    motor1.setRPM(150); // Motor 1 mais rápido
    motor2.setRPM(100); // Motor 2 mais lento
    
    // Configurar aceleração
    motor1.setAcceleration(3000);
    motor2.setAcceleration(2000);
    
    Serial.println("Motores inicializados!");
    Serial.println("Comandos:");
    Serial.println("1 - Mover motor 1 (200 steps)");
    Serial.println("2 - Mover motor 2 (200 steps)");
    Serial.println("3 - Mover ambos motores simultaneamente");
    Serial.println("4 - Sequência automática");
    Serial.println("5 - Parar todos os motores");
    Serial.println("6 - Status dos motores");
    Serial.println("7 - Resetar posições");
}

void loop() {
    // OBRIGATÓRIO: Executar ambos os motores
    motor1.run();
    motor2.run();
    
    // Executar sequência automática se ativa
    if (sequenceRunning) {
        executeSequence();
    }
    
    // Processar comandos seriais
    if (Serial.available()) {
        char command = Serial.read();
        
        switch (command) {
            case '1':
                Serial.println("Movendo motor 1 (200 steps)...");
                motor1.step(200);
                break;
                
            case '2':
                Serial.println("Movendo motor 2 (200 steps)...");
                motor2.step(200);
                break;
                
            case '3':
                Serial.println("Movendo ambos motores simultaneamente...");
                motor1.step(300);
                motor2.step(-200);
                break;
                
            case '4':
                Serial.println("Iniciando sequência automática...");
                startSequence();
                break;
                
            case '5':
                motor1.stop();
                motor2.stop();
                sequenceRunning = false;
                Serial.println("Todos os motores parados!");
                break;
                
            case '6':
                printMotorsStatus();
                break;
                
            case '7':
                motor1.resetPosition();
                motor2.resetPosition();
                Serial.println("Posições resetadas!");
                break;
                
            default:
                if (command != '\n' && command != '\r') {
                    Serial.println("Comando inválido!");
                }
                break;
        }
        
        // Limpar buffer serial
        while (Serial.available()) {
            Serial.read();
        }
    }
}

void startSequence() {
    sequenceRunning = true;
    sequenceStartTime = millis();
    currentSequence = 0;
    Serial.println("Sequência iniciada!");
}

void executeSequence() {
    unsigned long currentTime = millis();
    unsigned long elapsed = currentTime - sequenceStartTime;
    
    switch (currentSequence) {
        case 0:
            if (elapsed >= 0) {
                Serial.println("Sequência 1: Motor 1 para frente");
                motor1.moveWithAcceleration(400);
                currentSequence++;
            }
            break;
            
        case 1:
            if (elapsed >= 2000 && !motor1.isRunning()) {
                Serial.println("Sequência 2: Motor 2 para trás");
                motor2.moveWithAcceleration(-300);
                currentSequence++;
            }
            break;
            
        case 2:
            if (elapsed >= 4000 && !motor2.isRunning()) {
                Serial.println("Sequência 3: Ambos motores simultaneamente");
                motor1.moveWithAcceleration(-200);
                motor2.moveWithAcceleration(250);
                currentSequence++;
            }
            break;
            
        case 3:
            if (elapsed >= 6000 && !motor1.isRunning() && !motor2.isRunning()) {
                Serial.println("Sequência 4: Voltando às posições iniciais");
                motor1.moveToPositionWithAcceleration(0);
                motor2.moveToPositionWithAcceleration(0);
                currentSequence++;
            }
            break;
            
        case 4:
            if (elapsed >= 8000 && !motor1.isRunning() && !motor2.isRunning()) {
                Serial.println("Sequência concluída!");
                sequenceRunning = false;
            }
            break;
    }
}

void printMotorsStatus() {
    Serial.println("\n=== Status dos Motores ===");
    
    Serial.println("Motor 1:");
    Serial.print("  Posição: ");
    Serial.println(motor1.getCurrentPosition());
    Serial.print("  Em movimento: ");
    Serial.println(motor1.isRunning() ? "Sim" : "Não");
    Serial.print("  Velocidade: ");
    Serial.print(motor1.getCurrentSpeed());
    Serial.println(" steps/s");
    
    Serial.println("Motor 2:");
    Serial.print("  Posição: ");
    Serial.println(motor2.getCurrentPosition());
    Serial.print("  Em movimento: ");
    Serial.println(motor2.isRunning() ? "Sim" : "Não");
    Serial.print("  Velocidade: ");
    Serial.print(motor2.getCurrentSpeed());
    Serial.println(" steps/s");
    
    Serial.print("Sequência ativa: ");
    Serial.println(sequenceRunning ? "Sim" : "Não");
    Serial.println("========================\n");
}
