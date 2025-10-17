/*
  Exemplo: Configuração de Largura do Pulso
  
  Este exemplo demonstra como configurar a largura do pulso
  para otimizar o funcionamento com diferentes drivers e motores.
  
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
    Serial.println("=== Exemplo: Configuração de Largura do Pulso ===");
    
    motor.begin();
    motor.enable();
    motor.setRPM(60); // Velocidade baixa para observação
    
    Serial.println("Largura do pulso padrão: 5μs");
    Serial.println("DM556 requer mínimo: 2.5μs");
    Serial.println("Recomendado: 3-10μs");
    Serial.println();
    
    Serial.println("Comandos:");
    Serial.println("1 - Testar com largura padrão (5μs)");
    Serial.println("2 - Testar com largura mínima (3μs)");
    Serial.println("3 - Testar com largura maior (10μs)");
    Serial.println("4 - Configurar largura personalizada");
    Serial.println("5 - Mostrar configuração atual");
    Serial.println("6 - Teste comparativo de larguras");
}

void loop() {
    motor.run();
    
    if (Serial.available()) {
        char cmd = Serial.read();
        
        switch (cmd) {
            case '1':
                testPulseWidth(5, "Padrão (5μs)");
                break;
                
            case '2':
                testPulseWidth(3, "Mínima (3μs)");
                break;
                
            case '3':
                testPulseWidth(10, "Maior (10μs)");
                break;
                
            case '4':
                configureCustomPulseWidth();
                break;
                
            case '5':
                Serial.print("Largura atual do pulso: ");
                Serial.print(motor.getPulseWidth());
                Serial.println(" μs");
                break;
                
            case '6':
                comparePulseWidths();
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

void testPulseWidth(uint8_t width, const char* description) {
    Serial.print("Testando largura ");
    Serial.print(description);
    Serial.print(" (");
    Serial.print(width);
    Serial.println("μs)...");
    
    motor.setPulseWidth(width);
    
    Serial.println("Movendo 50 steps para frente:");
    motor.step(50);
    delay(3000);
    
    Serial.println("Movendo 50 steps para trás:");
    motor.step(-50);
    delay(3000);
    
    Serial.println("Teste concluído!");
    Serial.println();
}

void configureCustomPulseWidth() {
    Serial.print("Largura atual: ");
    Serial.print(motor.getPulseWidth());
    Serial.println(" μs");
    Serial.println("Digite a nova largura (3-255 μs):");
    
    while (!Serial.available()) {
        motor.run();
    }
    
    int width = Serial.parseInt();
    
    if (width >= 3 && width <= 255) {
        motor.setPulseWidth(width);
        Serial.print("Largura configurada para: ");
        Serial.print(motor.getPulseWidth());
        Serial.println(" μs");
        
        Serial.println("Testando nova configuração...");
        motor.step(25);
        delay(2000);
        motor.step(-25);
    } else {
        Serial.println("Valor inválido! Use entre 3 e 255 μs");
    }
}

void comparePulseWidths() {
    Serial.println("\n=== Comparação de Larguras de Pulso ===");
    
    uint8_t widths[] = {3, 5, 10, 15};
    const char* descriptions[] = {"Mínima", "Padrão", "Média", "Alta"};
    
    for (int i = 0; i < 4; i++) {
        Serial.print("Testando ");
        Serial.print(descriptions[i]);
        Serial.print(" (");
        Serial.print(widths[i]);
        Serial.println("μs):");
        
        motor.setPulseWidth(widths[i]);
        
        Serial.println("  Movendo 25 steps...");
        motor.step(25);
        delay(2000);
        
        Serial.println("  Voltando...");
        motor.step(-25);
        delay(2000);
        
        Serial.println();
    }
    
    Serial.println("Comparação concluída!");
    Serial.println("Observe se há diferenças no funcionamento");
    Serial.println("===============================\n");
}
