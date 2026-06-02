#pragma once
#include "stm32f0xx_hal.h"

class Buzzer {
public:
    // Configure with specific timer and GPIO parameters
    Buzzer(TIM_TypeDef* tim, uint32_t channel, GPIO_TypeDef* port, uint16_t pin, uint8_t alternateFunction, bool isComplementary = false);
    
    void begin();
    
    // Set frequency (Hz). 0 will stop the buzzer.
    void setFrequency(uint32_t freq);
    
    // Stop the buzzer
    void stop();

private:
    TIM_HandleTypeDef htim;
    TIM_TypeDef* _tim;
    uint32_t _channel;
    GPIO_TypeDef* _port;
    uint16_t _pin;
    uint8_t _af;
    bool _isComplementary;
    
    // Internal timer clock assuming 48MHz and PSC=47
    const uint32_t timer_clk_hz = 1000000;
};
