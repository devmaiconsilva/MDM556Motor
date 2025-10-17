
/*Desenvolvedor: Maicon Silva - email: dev.maiconsilva@gmail.com*/
#include "MDM556Motor.h"

// Construtor
MDM556Motor::MDM556Motor(uint8_t pulsePin, uint8_t directionPin, uint8_t enablePin, 
                       uint16_t stepsPerRev) {
    this->pulsePin = pulsePin;
    this->directionPin = directionPin;
    this->enablePin = enablePin;
    this->stepsPerRevolution = stepsPerRev;
    
    this->isEnabled = false;
    this->currentDirection = true;
    this->clockWise = true;  // Padrão: HIGH = sentido horário
    this->currentPosition = 0;
    this->targetPosition = 0;
    this->stepsToMove = 0;
    
    this->maxStepsPerSecond = 1000;
    this->stepDelayMicros = 1000000 / maxStepsPerSecond;
    this->pulseWidthMicros = 5;  // Largura padrão de 5μs (mínimo DM556: 2.5μs)
    
    this->lastStepTime = 0;
    this->lastPulseTime = 0;
    this->pulseState = false;
    this->currentMode = MoveMode::IDLE;
    
    // Inicializar variáveis de aceleração
    this->acceleration = 1000; // steps/s² padrão
    this->maxSpeed = maxStepsPerSecond;
    this->currentSpeed = 0;
    this->accelerationSteps = 0;
    this->decelerationSteps = 0;
    this->useAcceleration = false;
}

void MDM556Motor::begin() {
    pinMode(pulsePin, OUTPUT);
    pinMode(directionPin, OUTPUT);
    pinMode(enablePin, OUTPUT);
    
    digitalWrite(enablePin, HIGH);  // Desabilitado inicialmente
    digitalWrite(pulsePin, LOW);
    digitalWrite(directionPin, currentDirection ? HIGH : LOW);
}

void MDM556Motor::enable() {
    digitalWrite(enablePin, LOW);
    isEnabled = true;
}

void MDM556Motor::disable() {
    digitalWrite(enablePin, HIGH);
    isEnabled = false;
    stop();
}

void MDM556Motor::setDirection(bool direction) {
    currentDirection = direction;
    
    // Aplicar lógica do clockWise
    bool pinState;
    if (clockWise) {
        // clockWise = true: HIGH = sentido horário
        pinState = direction ? HIGH : LOW;
    } else {
        // clockWise = false: LOW = sentido horário
        pinState = direction ? LOW : HIGH;
    }
    
    digitalWrite(directionPin, pinState);
}

void MDM556Motor::toggleDirection() {
    currentDirection = !currentDirection;
    
    // Aplicar lógica do clockWise
    bool pinState;
    if (clockWise) {
        // clockWise = true: HIGH = sentido horário
        pinState = currentDirection ? HIGH : LOW;
    } else {
        // clockWise = false: LOW = sentido horário
        pinState = currentDirection ? LOW : HIGH;
    }
    
    digitalWrite(directionPin, pinState);
}

void MDM556Motor::step(int steps) {
    if (!isEnabled || steps == 0) return;
    
    setDirection(steps > 0);
    stepsToMove = abs(steps);
    currentMode = MoveMode::STEPPING;
    lastStepTime = micros();
}

void MDM556Motor::moveToPosition(uint32_t position) {
    if (!isEnabled) return;
    
    targetPosition = position;
    int32_t relativeSteps = targetPosition - currentPosition;
    
    if (relativeSteps != 0) {
        setDirection(relativeSteps > 0);
        stepsToMove = abs(relativeSteps);
        currentMode = MoveMode::POSITIONING;
        lastStepTime = micros();
    } else {
        currentMode = MoveMode::IDLE;
    }
}

void MDM556Motor::moveRelative(int32_t steps) {
    if (!isEnabled) return;
    
    targetPosition = currentPosition + steps;
    moveToPosition(targetPosition);
}

// Nova função: Pulsos somente no sentido horário (forward)
void MDM556Motor::pulseForward(uint32_t pulseCount) {
    if (!isEnabled || pulseCount == 0) return;
    
    setDirection(true);  // Sentido horário (considerando clockWise)
    stepsToMove = pulseCount;
    currentMode = MoveMode::PULSING_FORWARD;
    lastStepTime = micros();
}

// Nova função: Pulsos somente no sentido anti-horário (reverse)
void MDM556Motor::pulseReverse(uint32_t pulseCount) {
    if (!isEnabled || pulseCount == 0) return;
    
    setDirection(false);  // Sentido anti-horário (considerando clockWise)
    stepsToMove = pulseCount;
    currentMode = MoveMode::PULSING_REVERSE;
    lastStepTime = micros();
}

// Nova função: Pulsos alternados entre direções
void MDM556Motor::pulseAlternating(uint32_t pulseCount, uint32_t forwardPulses, uint32_t reversePulses) {
    if (!isEnabled || pulseCount == 0) return;
    
    // Esta função requer uma implementação mais complexa
    // Para simplificar, vamos fazer apenas uma direção por vez
    // Em uma implementação real, você poderia usar um array de sequências
    pulseForward(pulseCount);
}

void MDM556Motor::setSpeed(uint32_t stepsPerSecond) {
    if (stepsPerSecond > 0) {
        maxStepsPerSecond = stepsPerSecond;
        stepDelayMicros = 1000000 / stepsPerSecond;
    }
}

void MDM556Motor::setRPM(uint16_t rpm) {
    uint32_t stepsPerSecond = (rpm * stepsPerRevolution) / 60;
    setSpeed(stepsPerSecond);
}

void MDM556Motor::run() {
    if (!isEnabled || currentMode == MoveMode::IDLE) return;
    
    unsigned long currentTime = micros();
    
    // Atualizar aceleração se necessário
    if (useAcceleration) {
        updateAcceleration();
    }
    
    // Verifica se é hora do próximo passo
    if (currentTime - lastStepTime >= stepDelayMicros) {
        updateMovement();
        lastStepTime = currentTime;
    }
    
    // Gera o pulso (largura de pulso fixa)
    generatePulse();
}

void MDM556Motor::updateMovement() {
    if (stepsToMove > 0) {
        // Gera um passo
        pulseState = true;
        lastPulseTime = micros();
        
        // Atualiza posição apenas nos modos que controlam posição
        if (currentMode == MoveMode::STEPPING || currentMode == MoveMode::POSITIONING) {
            if (currentDirection) {
                currentPosition++;
            } else {
                currentPosition--;
            }
        }
        // Nos modos PULSING, não atualiza a posição (apenas gera pulsos)
        
        stepsToMove--;
        
        // Verifica se completou o movimento
        if (stepsToMove == 0) {
            if (currentMode == MoveMode::POSITIONING) {
                // Garante que chegou na posição exata
                currentPosition = targetPosition;
            }
            currentMode = MoveMode::IDLE;
        }
    }
}

void MDM556Motor::generatePulse() {
    if (pulseState) {
        unsigned long currentTime = micros();
        
        // Pulso alto pela largura configurada
        digitalWrite(pulsePin, HIGH);
        
        // Verifica se já passou tempo suficiente para terminar o pulso
        if (currentTime - lastPulseTime >= pulseWidthMicros) {
            digitalWrite(pulsePin, LOW);
            pulseState = false;
        }
    }
}

void MDM556Motor::stop() {
    stepsToMove = 0;
    currentMode = MoveMode::IDLE;
    digitalWrite(pulsePin, LOW);
    pulseState = false;
    useAcceleration = false;
    currentSpeed = 0;
}

bool MDM556Motor::isRunning() {
    return currentMode != MoveMode::IDLE;
}

uint32_t MDM556Motor::getCurrentPosition() {
    return currentPosition;
}

bool MDM556Motor::isMotorEnabled() {
    return isEnabled;
}

bool MDM556Motor::getCurrentDirection() {
    return currentDirection;
}

int32_t MDM556Motor::getRemainingSteps() {
    return stepsToMove;
}

void MDM556Motor::setMicrostepping(uint8_t microsteps) {
    uint16_t baseSteps = 200;
    stepsPerRevolution = baseSteps * microsteps;
}

// Funções de aceleração/desaceleração
void MDM556Motor::setAcceleration(uint32_t stepsPerSecondPerSecond) {
    acceleration = stepsPerSecondPerSecond;
}

void MDM556Motor::setMaxSpeed(uint32_t stepsPerSecond) {
    maxSpeed = stepsPerSecond;
    maxStepsPerSecond = stepsPerSecond;
    stepDelayMicros = 1000000 / stepsPerSecond;
}

// Funções de movimento com aceleração
void MDM556Motor::moveWithAcceleration(int32_t steps) {
    if (!isEnabled || steps == 0) return;
    
    setDirection(steps > 0);
    stepsToMove = abs(steps);
    currentMode = MoveMode::STEPPING;
    useAcceleration = true;
    currentSpeed = 0;
    
    // Calcular pontos de aceleração e desaceleração
    uint32_t totalSteps = stepsToMove;
    accelerationSteps = min(totalSteps / 2, (maxSpeed * maxSpeed) / (2 * acceleration));
    decelerationSteps = accelerationSteps;
    
    lastStepTime = micros();
}

void MDM556Motor::moveToPositionWithAcceleration(uint32_t position) {
    if (!isEnabled) return;
    
    targetPosition = position;
    int32_t relativeSteps = targetPosition - currentPosition;
    
    if (relativeSteps != 0) {
        moveWithAcceleration(relativeSteps);
        currentMode = MoveMode::POSITIONING;
    } else {
        currentMode = MoveMode::IDLE;
    }
}

// Funções de calibração
void MDM556Motor::resetPosition() {
    currentPosition = 0;
    targetPosition = 0;
}

void MDM556Motor::setPosition(uint32_t position) {
    currentPosition = position;
    targetPosition = position;
}

// Funções de diagnóstico
uint32_t MDM556Motor::getStepsPerRevolution() {
    return stepsPerRevolution;
}

uint32_t MDM556Motor::getCurrentSpeed() {
    return currentSpeed;
}

uint32_t MDM556Motor::getMaxSpeed() {
    return maxSpeed;
}

// Métodos para configuração de sentido horário
void MDM556Motor::setClockWise(bool clockwise) {
    clockWise = clockwise;
    // Reaplicar a direção atual com a nova configuração
    setDirection(currentDirection);
}

bool MDM556Motor::getClockWise() {
    return clockWise;
}

void MDM556Motor::setClockWiseDirection(bool clockwise) {
    setClockWise(clockwise);
}

// Métodos para configuração de largura do pulso
void MDM556Motor::setPulseWidth(uint8_t widthMicros) {
    // Validar largura mínima (DM556 requer mínimo 2.5μs)
    if (widthMicros >= 3) {
        pulseWidthMicros = widthMicros;
    } else {
        pulseWidthMicros = 3; // Mínimo seguro
    }
}

uint8_t MDM556Motor::getPulseWidth() {
    return pulseWidthMicros;
}

// Função privada para atualizar aceleração
void MDM556Motor::updateAcceleration() {
    if (!useAcceleration) return;
    
    uint32_t stepsCompleted = stepsToMove - getRemainingSteps();
    
    if (stepsCompleted < accelerationSteps) {
        // Fase de aceleração
        currentSpeed = acceleration * stepsCompleted / 1000000; // Convertendo para steps/s
        currentSpeed = min(currentSpeed, maxSpeed);
    } else if (stepsCompleted >= (stepsToMove - decelerationSteps)) {
        // Fase de desaceleração
        uint32_t decelSteps = stepsToMove - stepsCompleted;
        currentSpeed = acceleration * decelSteps / 1000000;
        currentSpeed = min(currentSpeed, maxSpeed);
    } else {
        // Fase de velocidade constante
        currentSpeed = maxSpeed;
    }
    
    // Atualizar delay baseado na velocidade atual
    if (currentSpeed > 0) {
        stepDelayMicros = 1000000 / currentSpeed;
    }
}