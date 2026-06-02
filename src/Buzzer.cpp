#include "Buzzer.h"
#include <string.h>

// Helper to enable GPIO clocks dynamically
static void enable_gpio_clock(GPIO_TypeDef* port) {
    if (port == GPIOA) __HAL_RCC_GPIOA_CLK_ENABLE();
    else if (port == GPIOB) __HAL_RCC_GPIOB_CLK_ENABLE();
    else if (port == GPIOC) __HAL_RCC_GPIOC_CLK_ENABLE();
    else if (port == GPIOD) __HAL_RCC_GPIOD_CLK_ENABLE();
    else if (port == GPIOF) __HAL_RCC_GPIOF_CLK_ENABLE();
}

// Helper to enable Timer clocks dynamically
static void enable_tim_clock(TIM_TypeDef* tim) {
    if (tim == TIM1) __HAL_RCC_TIM1_CLK_ENABLE();
    else if (tim == TIM2) __HAL_RCC_TIM2_CLK_ENABLE();
    else if (tim == TIM3) __HAL_RCC_TIM3_CLK_ENABLE();
    else if (tim == TIM14) __HAL_RCC_TIM14_CLK_ENABLE();
    else if (tim == TIM15) __HAL_RCC_TIM15_CLK_ENABLE();
    // Add more if needed
}

Buzzer::Buzzer(TIM_TypeDef* tim, uint32_t channel, GPIO_TypeDef* port, uint16_t pin, uint8_t af, bool isComplementary)
    : _tim(tim), _channel(channel), _port(port), _pin(pin), _af(af), _isComplementary(isComplementary) {
    memset(&htim, 0, sizeof(htim));
}

void Buzzer::begin() {
    enable_gpio_clock(_port);
    enable_tim_clock(_tim);

    // Initialize GPIO Pin
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = _pin;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = _af;
    HAL_GPIO_Init(_port, &GPIO_InitStruct);

    // Initialize Timer for PWM
    htim.Instance = _tim;
    htim.Init.Prescaler = 47; // 48 MHz / 48 = 1 MHz clock
    htim.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim.Init.Period = 999;
    htim.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    HAL_TIM_PWM_Init(&htim);

    TIM_OC_InitTypeDef sConfigOC = {0};
    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.Pulse = 500; // default 50% duty
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
    HAL_TIM_PWM_ConfigChannel(&htim, &sConfigOC, _channel);
}

void Buzzer::setFrequency(uint32_t freq) {
    if (freq == 0) {
        stop();
        return;
    }
    
    uint32_t arr = (timer_clk_hz / freq);
    if (arr == 0) arr = 1;
    arr -= 1;
    if (arr > 0xFFFF) arr = 0xFFFF; // Clamp to 16-bit Timer Limit
    
    __HAL_TIM_SET_AUTORELOAD(&htim, arr);
    __HAL_TIM_SET_COMPARE(&htim, _channel, (arr + 1) / 2); // 50% duty
    __HAL_TIM_SET_COUNTER(&htim, 0);
    
    HAL_TIM_GenerateEvent(&htim, TIM_EVENTSOURCE_UPDATE);
    if (_isComplementary) {
        HAL_TIMEx_PWMN_Start(&htim, _channel);
    } else {
        HAL_TIM_PWM_Start(&htim, _channel);
    }
}

void Buzzer::stop() {
    if (_isComplementary) {
        HAL_TIMEx_PWMN_Stop(&htim, _channel);
    } else {
        HAL_TIM_PWM_Stop(&htim, _channel);
    }
}
