/*Desenvolvedor: Maicon Silva - email: dev.maiconsilva@gmail.com*/

#ifndef MDM556_MOTOR_H
#define MDM556_MOTOR_H

#include <Arduino.h>

class MDM556Motor {
private:
    uint8_t pulsePin;
    uint8_t directionPin;
    uint8_t enablePin;
    
    // Configurações do motor
    uint16_t stepsPerRevolution;
    uint32_t maxStepsPerSecond;
    uint32_t stepDelayMicros;
    uint8_t pulseWidthMicros;  // Largura do pulso em microssegundos
    
    // Estado do motor
    bool isEnabled;
    bool currentDirection;
    bool clockWise;  // Define qual sinal corresponde ao sentido horário
    uint32_t currentPosition;
    uint32_t targetPosition;
    int32_t stepsToMove;
    
    // Controle de timing
    unsigned long lastStepTime;
    unsigned long lastPulseTime;
    bool pulseState;
    
    // Modos de operação
    enum class MoveMode {
        IDLE,
        STEPPING,
        POSITIONING,
        PULSING_FORWARD,
        PULSING_REVERSE
    };
    MoveMode currentMode;

public:
    // Construtor
    MDM556Motor(uint8_t pulsePin, uint8_t directionPin, uint8_t enablePin, 
               uint16_t stepsPerRev = 200);
    
    // Métodos básicos
    void begin();
    void enable();
    void disable();
    void setDirection(bool direction);
    void toggleDirection();
    
    // Configuração de sentido horário
    void setClockWise(bool clockwise);
    bool getClockWise();
    void setClockWiseDirection(bool clockwise);
    
    // Configuração de largura do pulso
    void setPulseWidth(uint8_t widthMicros);
    uint8_t getPulseWidth();
    
    // Controle de movimento (não-bloqueante)
    void step(int steps);
    void moveToPosition(uint32_t position);
    void moveRelative(int32_t steps);
    
    // Novas funções para pulsos direcionais
    void pulseForward(uint32_t pulseCount);
    void pulseReverse(uint32_t pulseCount);
    void pulseAlternating(uint32_t pulseCount, uint32_t forwardPulses, uint32_t reversePulses);
    
    // Controle de velocidade
    void setSpeed(uint32_t stepsPerSecond);
    void setRPM(uint16_t rpm);
    
    // Executar o motor (deve ser chamado frequentemente no loop)
    void run();
    
    // Controle de estado
    void stop();
    bool isRunning();
    
    // Informações
    uint32_t getCurrentPosition();
    bool isMotorEnabled();
    bool getCurrentDirection();
    int32_t getRemainingSteps();
    
    // Configuração de microstepping
    void setMicrostepping(uint8_t microsteps);
    
    // Funções de aceleração/desaceleração
    void setAcceleration(uint32_t stepsPerSecondPerSecond);
    void setMaxSpeed(uint32_t stepsPerSecond);
    
    // Funções de movimento com aceleração
    void moveWithAcceleration(int32_t steps);
    void moveToPositionWithAcceleration(uint32_t position);
    
    // Funções de calibração
    void resetPosition();
    void setPosition(uint32_t position);
    
    // Funções de diagnóstico
    uint32_t getStepsPerRevolution();
    uint32_t getCurrentSpeed();
    uint32_t getMaxSpeed();

private:
    void generatePulse();
    void updateMovement();
    void updateAcceleration();
    
    // Variáveis para aceleração
    uint32_t acceleration;
    uint32_t maxSpeed;
    uint32_t currentSpeed;
    uint32_t accelerationSteps;
    uint32_t decelerationSteps;
    bool useAcceleration;
};

#endif