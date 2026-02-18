/**
 * Minimal LED blink for NUCLEO-F413ZH using STM32Cube HAL.
 *
 * SYSCLK = 100 MHz (HSE 8 MHz bypass from ST-LINK, PLL)
 * HCLK   = 100 MHz (AHB /1)
 * APB1   =  50 MHz (APB1 /2, max 50 MHz)
 * APB2   = 100 MHz (APB2 /1)
 * Flash  = 3 wait states
 *
 * LED1 (green) = PB0, active-high
 * LED2 (blue)  = PB7, active-high
 * LED3 (red)   = PB14, active-high
 */

#include "stm32f4xx_hal.h"

/* ------------------------------------------------------------------ */
/* Forward declarations                                                */
/* ------------------------------------------------------------------ */
static void SystemClock_Config(void);
static void GPIO_LED_Init(void);
void Error_Handler(void);

/* ------------------------------------------------------------------ */
/* LED defines                                                         */
/* ------------------------------------------------------------------ */
#define LED1_PIN        GPIO_PIN_0
#define LED2_PIN        GPIO_PIN_7
#define LED3_PIN        GPIO_PIN_14
#define LED_PORT        GPIOB
#define LED_CLK_EN()    __HAL_RCC_GPIOB_CLK_ENABLE()

/* ------------------------------------------------------------------ */
/* main                                                                */
/* ------------------------------------------------------------------ */
int main(void)
{
    HAL_Init();
    SystemClock_Config();
    GPIO_LED_Init();

    while (1)
    {
        /* Cycle: green -> blue -> red */
        HAL_GPIO_WritePin(LED_PORT, LED1_PIN, GPIO_PIN_SET);
        HAL_Delay(300);
        HAL_GPIO_WritePin(LED_PORT, LED1_PIN, GPIO_PIN_RESET);

        HAL_GPIO_WritePin(LED_PORT, LED2_PIN, GPIO_PIN_SET);
        HAL_Delay(300);
        HAL_GPIO_WritePin(LED_PORT, LED2_PIN, GPIO_PIN_RESET);

        HAL_GPIO_WritePin(LED_PORT, LED3_PIN, GPIO_PIN_SET);
        HAL_Delay(300);
        HAL_GPIO_WritePin(LED_PORT, LED3_PIN, GPIO_PIN_RESET);
    }
}

/* ------------------------------------------------------------------ */
/* System Clock: 100 MHz from HSE 8 MHz bypass + PLL                   */
/*                                                                     */
/* HSE 8 MHz / PLLM=4 = 2 MHz  ->  x PLLN=100 = 200 MHz VCO          */
/*   / PLLP=2 = 100 MHz SYSCLK                                        */
/*   / PLLQ=4 =  50 MHz (for USB/SDIO/RNG if needed)                  */
/* ------------------------------------------------------------------ */
static void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    /* Enable Power Control clock */
    __HAL_RCC_PWR_CLK_ENABLE();

    /* Voltage scaling: Scale 1 for up to 100 MHz */
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

    /* HSE oscillator: 8 MHz bypass from ST-LINK MCO */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState       = RCC_HSE_BYPASS;
    RCC_OscInitStruct.PLL.PLLState   = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource  = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLM       = 4;
    RCC_OscInitStruct.PLL.PLLN       = 100;
    RCC_OscInitStruct.PLL.PLLP       = RCC_PLLP_DIV2;
    RCC_OscInitStruct.PLL.PLLQ       = 4;

    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    /* Bus clocks: SYSCLK=100, HCLK=100, APB1=50, APB2=100 */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_SYSCLK |
                                  RCC_CLOCKTYPE_HCLK   |
                                  RCC_CLOCKTYPE_PCLK1  |
                                  RCC_CLOCKTYPE_PCLK2;

    RCC_ClkInitStruct.SYSCLKSource   = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider  = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
    {
        Error_Handler();
    }
}

/* ------------------------------------------------------------------ */
/* GPIO init: PB0/PB7/PB14 push-pull outputs for LED1/LED2/LED3        */
/* ------------------------------------------------------------------ */
static void GPIO_LED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    LED_CLK_EN();

    GPIO_InitStruct.Pin   = LED1_PIN | LED2_PIN | LED3_PIN;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(LED_PORT, &GPIO_InitStruct);

    /* Start with all LEDs off */
    HAL_GPIO_WritePin(LED_PORT, LED1_PIN | LED2_PIN | LED3_PIN, GPIO_PIN_RESET);
}

/* ------------------------------------------------------------------ */
/* Error handler: hang                                                 */
/* ------------------------------------------------------------------ */
void Error_Handler(void)
{
    __disable_irq();
    while (1) {}
}

/* ================================================================== */
/* Cortex-M4 exception / interrupt handlers                            */
/*                                                                     */
/* These are referenced by the startup file's vector table.            */
/* PlatformIO provides the startup .s file automatically.              */
/* ================================================================== */

void NMI_Handler(void)         {}
void HardFault_Handler(void)   { while (1) {} }
void MemManage_Handler(void)   { while (1) {} }
void BusFault_Handler(void)    { while (1) {} }
void UsageFault_Handler(void)  { while (1) {} }
void SVC_Handler(void)         {}
void DebugMon_Handler(void)    {}
void PendSV_Handler(void)      {}

void SysTick_Handler(void)
{
    HAL_IncTick();
}
