#include "stm32f0xx_hal.h"
#include "MusicPlayer.h"

void SystemClock_Config(void);
void Error_Handler(void);

void SystemClock_Config_48MHz()
{
    // Use HSI48 (48 MHz internal) - SYSCLK = 48 MHz, PCLK = 48 MHz.
    RCC_OscInitTypeDef osc{};
    osc.OscillatorType = RCC_OSCILLATORTYPE_HSI48;
    osc.HSI48State     = RCC_HSI48_ON;
    osc.PLL.PLLState   = RCC_PLL_OFF;
    HAL_RCC_OscConfig(&osc);

    RCC_ClkInitTypeDef clk{};
    clk.ClockType      = RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_PCLK1;
    clk.SYSCLKSource   = RCC_SYSCLKSOURCE_HSI48;
    clk.AHBCLKDivider  = RCC_SYSCLK_DIV1;
    clk.APB1CLKDivider = RCC_HCLK_DIV1;
    HAL_RCC_ClockConfig(&clk, FLASH_LATENCY_1);
}

extern "C" {
    void SysTick_Handler(void)
    {
        HAL_IncTick();
    }

    int main(void)
    {
        HAL_Init();
        SystemClock_Config_48MHz();
        
        // Buzzer 1 for Music (PA0 / TIM2 CH1)
        Buzzer musicBuzzer(TIM2, TIM_CHANNEL_1, GPIOA, GPIO_PIN_0, GPIO_AF2_TIM2);
        
        // Buzzer 2 for SFX (PA1 / TIM15 CH1N)
        Buzzer sfxBuzzer(TIM15, TIM_CHANNEL_1, GPIOA, GPIO_PIN_1, GPIO_AF5_TIM15, true);

        MusicPlayer player(musicBuzzer, sfxBuzzer);
        player.begin();

        // Background Melody
       Note menuBGM[] = {
    {392, 400}, {0, 50},
    {349, 400}, {0, 50},
    {294, 600}, {0, 100},

    {349, 400}, {0, 50},
    {392, 400}, {0, 50},
    {440, 600}, {0, 100},

    {392, 400}, {0, 50},
    {349, 400}, {0, 50},
    {294, 800}, {0, 200},

    // Variatie 1
    {262, 400}, {0, 50},
    {294, 400}, {0, 50},
    {349, 600}, {0, 100},

    {392, 400}, {0, 50},
    {349, 400}, {0, 50},
    {330, 600}, {0, 100},

    {294, 400}, {0, 50},
    {262, 400}, {0, 50},
    {220, 800}, {0, 200},

    // Variatie 2
    {294, 400}, {0, 50},
    {330, 400}, {0, 50},
    {392, 600}, {0, 100},

    {349, 400}, {0, 50},
    {294, 400}, {0, 50},
    {262, 600}, {0, 100},

    {294, 400}, {0, 50},
    {349, 400}, {0, 50},
    {392, 800}, {0, 200},

    // Terug naar begin
    {392, 400}, {0, 50},
    {349, 400}, {0, 50},
    {294, 1000}, {0, 300}
};

Note gameBGM[] = {
    {262, 600}, {0, 100},
    {330, 400}, {0, 100},
    {392, 600}, {0, 200},

    {349, 600}, {0, 100},
    {330, 400}, {0, 100},
    {294, 600}, {0, 200},

    {262, 600}, {0, 100},
    {330, 400}, {0, 100},
    {440, 600}, {0, 200},

    {392, 600}, {0, 100},
    {349, 400}, {0, 100},
    {330, 800}, {0, 300},

    {294, 600}, {0, 100},
    {330, 400}, {0, 100},
    {392, 600}, {0, 200},

    {349, 600}, {0, 100},
    {330, 400}, {0, 100},
    {262, 1000}, {0, 400}
};
        
        // Jump sound effect
        Note jumpSfx[] = {
            {500, 20}, {350, 20} 
        };

        Note dashSfx[] = {
            {2200, 10}, {1800, 10}, {1400, 10}, {1000, 10}, {700, 10}, {500, 10}
        };

        Note deathSfx[] = {
            {800, 50}, {700, 50}, {600, 50}, {500, 50}, {450, 50}, {400, 50}, {300, 50}
        };

        Note walkSfx[] = {
            {200, 10}, {0, 90}, {160, 10}, {0, 90}
        };

        Note victorySfx[] = {
           {392, 120}, {0, 20}, {523, 120}, {0, 20}, {659, 120}, {0, 20}, {784, 120}, {0, 20}, {1047, 500}
        };

        //achtergond muziek starten
        player.playMusic(gameBGM, sizeof(gameBGM)/sizeof(gameBGM[0]), true);

        uint32_t last_sfx_time = HAL_GetTick();

        while (1) {
            // Update the player frequently in your main loop
            player.update();

            // Play the sound effect every 4 seconds to test
            if (HAL_GetTick() - last_sfx_time > 1000) {
                player.playSFX(victorySfx, sizeof(victorySfx)/sizeof(victorySfx[0]));
                last_sfx_time = HAL_GetTick();
            }
        }

        return 0; 
    }
}