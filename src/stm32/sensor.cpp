#include "sensor.h"

// #define TRIG_PORT GPIOA
// #define TRIG_PIN  GPIO_PIN_8    

// #define ECHO_PORT GPIOA
// #define ECHO_PIN  GPIO_PIN_9    

// // I2C1
// #define I2C_PORT    GPIOB
// #define I2C_SCL_PIN GPIO_PIN_8  
// #define I2C_SDA_PIN GPIO_PIN_9  

// extern I2C_HandleTypeDef hi2c1;
// extern TIM_HandleTypeDef htim2;

void gpio_init(void){

    __HAL_RCC_GPIOA_CLK_ENABLE();
    GPIO_InitTypeDef gpio = {};

    gpio.Pin = TRIG_PIN;
    gpio.Mode = GPIO_MODE_OUTPUT_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(TRIG_PORT, &gpio);
     
    gpio.Pin = ECHO_PIN;
    gpio.Mode = GPIO_MODE_INPUT;
    gpio.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(ECHO_PORT, &gpio);

    

}
void i2c_init(void)
{
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_I2C1_CLK_ENABLE();
    GPIO_InitTypeDef gpio = {};
    gpio.Pin = GPIO_PIN_8 | GPIO_PIN_9;
    gpio.Mode = GPIO_MODE_AF_OD;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_HIGH;
    gpio.Alternate = GPIO_AF4_I2C1;

    HAL_GPIO_Init(GPIOB, &gpio);


}
void timer2_init(void)
{

     __HAL_RCC_TIM2_CLK_ENABLE();

    htim2.Instance = TIM2;
    htim2.Init.Prescaler = 15U;  
    htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim2.Init.Period = 0xFFFFFFFFU;

    HAL_TIM_Base_Init(&htim2);
    HAL_TIM_Base_Start(&htim2);
}

// Ultrasonic sensor
void delay_us(uint32_t us);
void sensor_trigger(void);
bool sensor_read_distance_cm(uint32_t* distance_cm);

// Send one command byte to the Mega
HAL_StatusTypeDef i2c_send_command(uint8_t command);