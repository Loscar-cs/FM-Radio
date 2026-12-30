#include "stm32l4xx_hal.h"

UART_HandleTypeDef huart2;

static void GPIO_Init();
static void USART2_Init();
static void Error_Handler();

void SysTick_Handler() 
{
        HAL_IncTick();
}

int main()
{
        HAL_Init();

        GPIO_Init();
        USART2_Init();

        uint8_t message[] = "UART RX Test ready. Type a character: \n";
        HAL_UART_Transmit(&huart2, message, sizeof(message) - 1, 100);
                
        uint8_t rx_byte;

        uint32_t last_led_toggle = HAL_GetTick();
        // Main application loop
        while (1)
        {
                HAL_StatusTypeDef status;

                status = HAL_UART_Receive(&huart2, &rx_byte, 1, 10);

                if (status == HAL_OK) {
                        if (HAL_UART_Transmit(&huart2, &rx_byte, 1, 100) != HAL_OK) {
                                Error_Handler();
                        }
                } else if (status != HAL_TIMEOUT) {
                        Error_Handler();
                }
                
                if ((HAL_GetTick() - last_led_toggle) >= 500) {
                        HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_3);
                        last_led_toggle = HAL_GetTick();
                }
        }
}

static void GPIO_Init() 
{
        __HAL_RCC_GPIOB_CLK_ENABLE();

        GPIO_InitTypeDef gpio = {0};

        gpio.Pin = GPIO_PIN_3;
        gpio.Mode = GPIO_MODE_OUTPUT_PP;
        gpio.Pull = GPIO_NOPULL;
        gpio.Speed = GPIO_SPEED_FREQ_LOW;
        HAL_GPIO_Init(GPIOB, &gpio);
}

static void USART2_Init()
{
        __HAL_RCC_GPIOA_CLK_ENABLE();
        __HAL_RCC_USART2_CLK_ENABLE();

        GPIO_InitTypeDef gpio = {0};

        gpio.Mode = GPIO_MODE_AF_PP;
        gpio.Pull = GPIO_NOPULL;
        gpio.Speed = GPIO_SPEED_FREQ_VERY_HIGH;

        gpio.Pin = GPIO_PIN_2;
        gpio.Alternate = GPIO_AF7_USART2;

        HAL_GPIO_Init(GPIOA, &gpio);

        gpio.Pin = GPIO_PIN_15;
        gpio.Alternate = GPIO_AF3_USART2;

        HAL_GPIO_Init(GPIOA, &gpio);

        huart2.Instance = USART2;
        huart2.Init.BaudRate = 115200;
        huart2.Init.WordLength = UART_WORDLENGTH_8B;
        huart2.Init.StopBits = UART_STOPBITS_1;
        huart2.Init.Parity = UART_PARITY_NONE;
        huart2.Init.Mode = UART_MODE_TX_RX;
        huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
        huart2.Init.OverSampling = UART_OVERSAMPLING_16;
        huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;

        huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;

        if (HAL_UART_Init(&huart2) != HAL_OK) {
                Error_Handler();
        } 
}

static void Error_Handler() 
{
        while (1) {
                HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_3);
                HAL_Delay(100);
        }
}