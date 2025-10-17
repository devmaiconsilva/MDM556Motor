# Documentação Técnica - Biblioteca MDM556Motor

## Especificações do Driver DM556

### Características Técnicas
- **Tensão de alimentação**: 9-42V DC
- **Corrente de saída**: 0.5-5.6A (ajustável)
- **Microstepping**: 1/1, 1/2, 1/4, 1/8, 1/16
- **Largura mínima de pulso**: 2.5μs
- **Frequência máxima**: 200kHz
- **Proteção**: Sobrecorrente, sobretensão, temperatura

### Configuração de Microstepping
| MS1 | MS2 | MS3 | Resolução | Steps/Rev (200 base) |
|-----|-----|-----|-----------|---------------------|
| 0   | 0   | 0   | 1/1       | 200                 |
| 1   | 0   | 0   | 1/2       | 400                 |
| 0   | 1   | 0   | 1/4       | 800                 |
| 1   | 1   | 0   | 1/8       | 1600                |
| 1   | 1   | 1   | 1/16      | 3200                |

## Especificações da Biblioteca

### Limitações de Performance
- **Velocidade máxima**: Limitada pela capacidade do microcontrolador
- **Precisão de timing**: ±1μs (baseado em `micros()`)
- **Frequência máxima de pulsos**: ~100kHz (ESP32)
- **Latência de comando**: <1ms

### Uso de Memória
- **RAM**: ~200 bytes por instância
- **Flash**: ~8KB (biblioteca completa)
- **Stack**: ~1KB por função de movimento

## Configuração de Pinagem

### ESP32 (Recomendado)
```cpp
// Pinos GPIO recomendados
#define PULSE_PIN 2      // GPIO2
#define DIRECTION_PIN 3  // GPIO3
#define ENABLE_PIN 4     // GPIO4
```

### Arduino Uno/Nano
```cpp
// Pinos digitais padrão
#define PULSE_PIN 2      // Digital 2
#define DIRECTION_PIN 3  // Digital 3
#define ENABLE_PIN 4     // Digital 4
```

## Configuração de Corrente

### Ajuste do Potenciômetro
1. Desconecte o motor
2. Meça a tensão entre GND e o potenciômetro
3. Ajuste para: `Vref = Corrente_desejada × 0.8`
4. Exemplo: Para 2A → Vref = 1.6V

### Tabela de Referência
| Corrente (A) | Vref (V) | Aplicação |
|--------------|----------|-----------|
| 0.5          | 0.4      | Motor pequeno |
| 1.0          | 0.8      | Motor médio |
| 2.0          | 1.6      | Motor grande |
| 3.0          | 2.4      | Motor industrial |

## Troubleshooting

### Problemas Comuns

#### Motor não move
- Verificar conexões de alimentação
- Verificar se ENABLE está LOW
- Verificar configuração de corrente
- Verificar se `motor.run()` está sendo chamado

#### Movimento irregular
- Verificar conexões dos sinais
- Ajustar corrente do motor
- Verificar se há interferência elétrica
- Usar cabos blindados

#### Perda de passos
- Reduzir velocidade máxima
- Aumentar corrente do motor
- Verificar carga mecânica
- Usar aceleração mais suave

#### Ruído excessivo
- Ajustar corrente para valor ideal
- Verificar microstepping
- Verificar ressonância mecânica
- Usar dampers se necessário

### Códigos de Erro
A biblioteca não implementa códigos de erro específicos, mas você pode monitorar:
- `isRunning()` - Se o motor está em movimento
- `getRemainingSteps()` - Steps restantes
- `getCurrentPosition()` - Posição atual

## Otimizações de Performance

### Para Máxima Velocidade
```cpp
// Configurações otimizadas
motor.setMaxSpeed(5000);        // 5000 steps/s
motor.setAcceleration(10000);   // Aceleração alta
motor.setMicrostepping(1);      // Sem microstepping
```

### Para Máxima Precisão
```cpp
// Configurações de precisão
motor.setMicrostepping(16);     // 1/16 microstepping
motor.setMaxSpeed(1000);        // Velocidade moderada
motor.setAcceleration(2000);    // Aceleração suave
```

### Para Movimentos Suaves
```cpp
// Configurações suaves
motor.setAcceleration(1000);    // Aceleração baixa
motor.setMaxSpeed(2000);        // Velocidade moderada
motor.setMicrostepping(8);      // Microstepping médio
```

## Integração com Outros Sistemas

### CNC
```cpp
// Configuração para CNC
#define STEPS_PER_MM 80
motor.setMaxSpeed(MAX_SPEED_MM_S * STEPS_PER_MM);
motor.setAcceleration(ACCELERATION_MM_S2 * STEPS_PER_MM);
```

### Robótica
```cpp
// Configuração para robótica
motor.setRPM(60);  // 1 RPM para movimento lento
motor.setAcceleration(500);  // Aceleração suave
```

### Automação Industrial
```cpp
// Configuração para automação
motor.setMaxSpeed(3000);  // Velocidade alta
motor.setAcceleration(5000);  // Aceleração rápida
```

## Compatibilidade

### Microcontroladores Suportados
- ✅ ESP32 (Recomendado)
- ✅ ESP8266
- ✅ Arduino Uno/Nano
- ✅ Arduino Mega
- ✅ Arduino Due
- ✅ Teensy 3.x/4.x

### Frameworks Suportados
- ✅ Arduino Framework
- ✅ ESP-IDF (com adaptações)
- ✅ PlatformIO

## Changelog

### v1.0.0
- Implementação inicial
- Controle básico de movimento
- Suporte a aceleração/desaceleração
- Múltiplos modos de operação

### Funcionalidades Futuras
- [ ] Suporte a encoder de feedback
- [ ] Controle de torque
- [ ] Compensação de backlash
- [ ] Interface I2C/SPI
- [ ] Suporte a múltiplos drivers em cascata

## Suporte

Para suporte técnico ou dúvidas:
- **Email**: dev.maiconsilva@gmail.com
- **GitHub**: [Link do repositório]
- **Documentação**: Este arquivo

## Licença

Esta biblioteca é distribuída sob licença MIT. Veja o arquivo LICENSE para mais detalhes.
