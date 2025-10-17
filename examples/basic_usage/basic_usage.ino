/*
  Exemplo de uso da biblioteca MDM556Motor
  
  Este exemplo demonstra como usar a biblioteca para controlar
  um motor de passo com driver DM556.
  
  Conexões:
  - DM556 PUL- -> Pino 2
  - DM556 DIR- -> Pino 3  
  - DM556 ENA- -> Pino 4
  - DM556 PUL+, DIR+, ENA+ -> 5V
  - DM556 VCC -> 12V (ou tensão do motor)
  - DM556 GND -> GND
*/

#include "MDM556Motor.h"

// Configuração dos pinos
#define PULSE_PIN 2
#define DIRECTION_PIN 3
#define ENABLE_PIN 4

// Criar instância do motor (200 steps por revolução)
MDM556Motor motor(PULSE_PIN, DIRECTION_PIN, ENABLE_PIN, 200);

void setup() {
    Serial.begin(115200);
    Serial.println("=== Exemplo MDM556Motor ===");
    
    // Inicializar o motor
    motor.begin();
    motor.enable();
    
    // Configurar velocidade
    motor.setRPM(100); // 100 RPM
    
    // Configurar aceleração (opcional)
    motor.setAcceleration(2000); // 2000 steps/s²
    motor.setMaxSpeed(2000);     // 2000 steps/s máximo
    
    Serial.println("Motor inicializado!");
    Serial.println("Comandos:");
    Serial.println("1 - Mover 200 steps para frente");
    Serial.println("2 - Mover 200 steps para trás");
    Serial.println("3 - Ir para posição 0");
    Serial.println("4 - Ir para posição 1000");
    Serial.println("5 - Movimento com aceleração (500 steps)");
    Serial.println("6 - Pulsos para frente (200 pulses)");
    Serial.println("7 - Pulsos para trás (200 pulses)");
    Serial.println("8 - Parar motor");
    Serial.println("9 - Status do motor");
    Serial.println("r - Resetar posição");
    Serial.println("s - Alterar velocidade");
}

void loop() {
    // OBRIGATÓRIO: Executar o motor no loop principal
    motor.run();
    
    // Processar comandos seriais
    if (Serial.available()) {
        char command = Serial.read();
        
        switch (command) {
            case '1':
                Serial.println("Movendo 200 steps para frente...");
                motor.step(200);
                break;
                
            case '2':
                Serial.println("Movendo 200 steps para trás...");
                motor.step(-200);
                break;
                
            case '3':
                Serial.println("Indo para posição 0...");
                motor.moveToPosition(0);
                break;
                
            case '4':
                Serial.println("Indo para posição 1000...");
                motor.moveToPosition(1000);
                break;
                
            case '5':
                Serial.println("Movimento com aceleração (500 steps)...");
                motor.moveWithAcceleration(500);
                break;
                
            case '6':
                Serial.println("Gerando 200 pulsos para frente...");
                motor.pulseForward(200);
                break;
                
            case '7':
                Serial.println("Gerando 200 pulsos para trás...");
                motor.pulseReverse(200);
                break;
                
            case '8':
                motor.stop();
                Serial.println("Motor parado!");
                break;
                
            case '9':
                printMotorStatus();
                break;
                
            case 'r':
                motor.resetPosition();
                Serial.println("Posição resetada para 0");
                break;
                
            case 's': {
                Serial.println("Digite a velocidade em RPM:");
                while (!Serial.available()) {
                    motor.run(); // Continuar executando o motor
                }
                int rpm = Serial.parseInt();
                motor.setRPM(rpm);
                Serial.print("Velocidade alterada para: ");
                Serial.print(rpm);
                Serial.println(" RPM");
                break;
            }
                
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
    
    // Mostrar status quando o motor estiver em movimento
    static unsigned long lastStatusTime = 0;
    if (motor.isRunning() && millis() - lastStatusTime > 1000) {
        printMotorStatus();
        lastStatusTime = millis();
    }
}

void printMotorStatus() {
    Serial.println("\n=== Status do Motor ===");
    Serial.print("Posição atual: ");
    Serial.println(motor.getCurrentPosition());
    Serial.print("Direção atual: ");
    Serial.println(motor.getCurrentDirection() ? "Frente" : "Trás");
    Serial.print("Motor habilitado: ");
    Serial.println(motor.isMotorEnabled() ? "Sim" : "Não");
    Serial.print("Motor em movimento: ");
    Serial.println(motor.isRunning() ? "Sim" : "Não");
    Serial.print("Steps restantes: ");
    Serial.println(motor.getRemainingSteps());
    Serial.print("Velocidade atual: ");
    Serial.print(motor.getCurrentSpeed());
    Serial.println(" steps/s");
    Serial.print("Steps por revolução: ");
    Serial.println(motor.getStepsPerRevolution());
    Serial.println("=======================\n");
}
