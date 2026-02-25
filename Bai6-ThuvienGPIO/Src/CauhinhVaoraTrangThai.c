/*
 * CauhinhVaoraTrangThai.c
 *
 *  Created on: Feb 25, 2026
 *      Author: DELL
 */
/**********************************************************************************/
/* 									INCLUDE FILES                                  */
/**********************************************************************************/
#include <stdio.h>
#include <stdint.h>
#include <stm32f401re.h>
#include <stm32f401re_rcc.h>
#include <stm32f401re_gpio.h>

/**********************************************************************************/
/* 							PRIVATE TYPES and DEFINITIONS                         */
/**********************************************************************************/
#define BUTTON_PRESS              0
#define BUTTON_RELEASE            1

// Định nghĩa cho LED GREEN
#define LED_GPIO_PORT             GPIOA
#define LED_GPIO_PIN              GPIO_Pin_0
#define LED_GPIO_CLOCK_EN         RCC_AHB1Periph_GPIOA

// Định nghĩa cho Buzzer
#define BUZZER_GPIO_PORT          GPIOC
#define BUZZER_GPIO_PIN           GPIO_Pin_9
#define BUZZER_GPIO_CLOCK_EN      RCC_AHB1Periph_GPIOC

// Định nghĩa cho Nút nhấn B2
#define BUTTON_GPIO_PORT          GPIOB
#define BUTTON_GPIO_PIN           GPIO_Pin_3
#define BUTTON_GPIO_CLOCK_EN      RCC_AHB1Periph_GPIOB

/**********************************************************************************/
/* 								PRIVATE FUNCTIONS PROTOTYPES                       */
/**********************************************************************************/
static void mainInit(void);
static void led_Init(void);
static void buzzer_Init(void);
static void buttonB2_Init(void);

/**********************************************************************************/
/* 									MAIN FUNCTION                                  */
/**********************************************************************************/
int main(void)
{
    // Bước 1: Khởi tạo tất cả các ngoại vi
    mainInit(); //

    while(1)
    {
        // Kiểm tra xem nút B2 có được nhấn hay không
        if(GPIO_ReadInputDataBit(BUTTON_GPIO_PORT, BUTTON_GPIO_PIN) == BUTTON_PRESS)
        {
            // Khi nhấn giữ: Bật LED và Bật Còi
            GPIO_SetBits(LED_GPIO_PORT, LED_GPIO_PIN);
            GPIO_SetBits(BUZZER_GPIO_PORT, BUZZER_GPIO_PIN);
        }
        else
        {
            // Khi ngừng nhấn giữ: Tắt LED và Tắt Còi
            GPIO_ResetBits(LED_GPIO_PORT, LED_GPIO_PIN);
            GPIO_ResetBits(BUZZER_GPIO_PORT, BUZZER_GPIO_PIN);
        }
    }
}

/**********************************************************************************/
/* 									PRIVATE FUNCTIONS                                */
/**********************************************************************************/

/**
 * @brief Khởi tạo hệ thống
 */
static void mainInit(void)
{
    led_Init();
    buzzer_Init();
    buttonB2_Init();
}

/**
 * @brief Cấu hình chân PA0 cho LED GREEN ở chế độ Output
 */
static void led_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // Cấp xung Clock cho Port A [cite: 99, 100]
    RCC_AHB1PeriphClockCmd(LED_GPIO_CLOCK_EN, ENABLE);

    GPIO_InitStructure.GPIO_Pin = LED_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;     // Chế độ Output
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; // Tốc độ 50MHz
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;    // Đẩy kéo Push-Pull
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;      // Trạng thái kéo lên

    GPIO_Init(LED_GPIO_PORT, &GPIO_InitStructure);    // Khởi tạo
}

/**
 * @brief Cấu hình chân PC9 cho Buzzer ở chế độ Output
 */
static void buzzer_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure; // [cite: 132]

    // Cấp xung Clock cho Port C [cite: 133]
    RCC_AHB1PeriphClockCmd(BUZZER_GPIO_CLOCK_EN, ENABLE);

    GPIO_InitStructure.GPIO_Pin = BUZZER_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;

    GPIO_Init(BUZZER_GPIO_PORT, &GPIO_InitStructure);
}

/**
 * @brief Cấu hình chân PB3 cho nút nhấn B2 ở chế độ Input
 */
static void buttonB2_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // Cấp xung Clock cho Port B [cite: 165, 166]
    RCC_AHB1PeriphClockCmd(BUTTON_GPIO_CLOCK_EN, ENABLE);

    GPIO_InitStructure.GPIO_Pin = BUTTON_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;      // Chế độ Input
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;      // Trạng thái kéo lên nguồn

    GPIO_Init(BUTTON_GPIO_PORT, &GPIO_InitStructure); //
}
