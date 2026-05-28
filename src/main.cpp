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
        
        // Buzzer 1 for Music (PA5 / TIM2 CH1)
        Buzzer musicBuzzer(TIM2, TIM_CHANNEL_1, GPIOA, GPIO_PIN_5, GPIO_AF2_TIM2);
        
        // Buzzer 2 for SFX (PA6 / TIM3 CH1)
        Buzzer sfxBuzzer(TIM3, TIM_CHANNEL_1, GPIOA, GPIO_PIN_6, GPIO_AF1_TIM3);

        MusicPlayer player(musicBuzzer, sfxBuzzer);
        player.begin();

        // Background Melody
        Note bgm[] = {
            {440, 200}, {0, 50}, {660, 200}, {0,50}, {880,300}, {0,100}, {660,300}, {0,200}
        };
        
        // Coin collection sound effect
        Note coinSfx[] = {
            {988, 100}, {1318, 200} // B5 -> E6
        };

        player.playMusic(bgm, sizeof(bgm)/sizeof(bgm[0]), true);

        uint32_t last_sfx_time = HAL_GetTick();

        while (1) {
            // Update the player frequently in your main loop
            player.update();

            // Play the sound effect every 4 seconds to test
            if (HAL_GetTick() - last_sfx_time > 4000) {
                player.playSFX(coinSfx, sizeof(coinSfx)/sizeof(coinSfx[0]));
                last_sfx_time = HAL_GetTick();
            }
        }

        return 0; 
    }
}