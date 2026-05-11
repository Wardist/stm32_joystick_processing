#include "main.h"
#include <string.h>
#include <stdio.h>
#include <stdint.h>
#include "stm32f4xx_hal.h"

#define RCC_BASE                0x40023800
#define RCC_AHB1ENR_off         0x30
#define RCC_APB2ENR_off         0x44

#define ADC_BASE                0x40012000
#define ADC1_off                0x000
#define CR2_off                 0x08
#define ADC_SQR3_off            0x34
#define ADC_DR_off              0x4C
#define ADC_SR_off              0x00
#define ADC_SMPR2_off           0x10

#define GPIOA_BASE              0x40020000
#define GPIOA_MODER_OFFSETT     0x00

UART_HandleTypeDef huart2;

void SystemClock_Config(void);
static void MX_USART2_UART_Init(void);

void print_str(char *s)
{
    HAL_UART_Transmit(&huart2, (uint8_t *)s, strlen(s), HAL_MAX_DELAY);
}

void print_num(uint32_t num)
{
    char buffer[32];
    sprintf(buffer, "%lu", num);
    print_str(buffer);
}

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_USART2_UART_Init();

    uint32_t Xval;
    uint32_t Yval;

    // turn on rcc for GPIOA
    volatile uint32_t *RCC_AHB1ENR = (volatile uint32_t *) (RCC_BASE + RCC_AHB1ENR_off);
    *RCC_AHB1ENR |= 0b1;

    // turn on rcc for ADC1
    volatile uint32_t *RCC_APB2ENR = (volatile uint32_t *) (RCC_BASE + RCC_APB2ENR_off);
    *RCC_APB2ENR |= 0b100000000;

    // set PA0 to analog mode only
    volatile uint32_t *GPIOA_MODER = (volatile uint32_t *) (GPIOA_BASE + GPIOA_MODER_OFFSETT);
    *GPIOA_MODER &= ~(0b1111);
    *GPIOA_MODER |=  (0b1111);

    // set SQ1 to channel 0
    volatile uint32_t *ADC1_SQR3 = (volatile uint32_t *) (ADC_BASE + ADC1_off + ADC_SQR3_off);
    *ADC1_SQR3 = 0;

    // sample time for channel 0
    volatile uint32_t *ADC1_SMPR2 = (volatile uint32_t *) (ADC_BASE + ADC1_off + ADC_SMPR2_off);
    *ADC1_SMPR2 &= ~(0b111111);
    *ADC1_SMPR2 |=  (0b111111);

    // enable ADC1
    volatile uint32_t *ADC1_CR2 = (volatile uint32_t *) (ADC_BASE + ADC1_off + CR2_off);
    *ADC1_CR2 |= 0b1;

    // status and data registers
    volatile uint32_t *ADC1_SR = (volatile uint32_t *) (ADC_BASE + ADC1_off + ADC_SR_off);
    volatile uint32_t *ADC1_DR = (volatile uint32_t *) (ADC_BASE + ADC1_off + ADC_DR_off);

    print_str("ADC test started\r\n");

    while (1)
    {
        // start conversion
        *ADC1_CR2 |= (1 << 30);

        // wait for end of conversion
        while (!(*ADC1_SR & (1 << 1)))
        {
        }
        // read ADC value
        Xval = *ADC1_DR & 0x0FFF;

        *ADC1_SQR3 ^= 1;

        // start conversion
        *ADC1_CR2 |= (1 << 30);

        // wait for end of conversion
        while (!(*ADC1_SR & (1 << 1)))
        {
        }
        // read ADC value
        Yval = *ADC1_DR & 0x0FFF;


			print_num(Xval);
			print_str(",");
			print_num(Yval);
			print_str("\r\n");

			HAL_Delay(200);






        *ADC1_SQR3 ^= 1;





    }
}

static void MX_USART2_UART_Init(void)
{
    __HAL_RCC_USART2_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Pin = GPIO_PIN_2 | GPIO_PIN_3;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART2;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    huart2.Instance = USART2;
    huart2.Init.BaudRate = 9600;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX_RX;
    huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;

    HAL_UART_Init(&huart2);
}

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
    HAL_RCC_OscConfig(&RCC_OscInitStruct);

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                                | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
    HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0);
}
