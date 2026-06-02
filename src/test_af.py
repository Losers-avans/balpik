import re
with open(r'C:\Users\cheve\.platformio\packages\framework-stm32cubef0\Drivers\STM32F0xx_HAL_Driver\Inc\stm32f0xx_hal_gpio_ex.h', 'r') as f:
    data = f.read()

# Let's find AF definitions for TIM2 and TIM15
print("TIM2 AFs:")
for line in data.splitlines():
    if 'TIM2' in line and '#define GPIO_AF' in line:
        print(line)
        
print("TIM15 AFs:")
for line in data.splitlines():
    if 'TIM15' in line and '#define GPIO_AF' in line:
        print(line)
