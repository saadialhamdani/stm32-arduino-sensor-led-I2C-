#pragma once

#include "stm32f4xx_hal.h"
#include "LedProtocol.h"

// Ultrasonic sensor
#define TRIG_PORT GPIOA
#define TRIG_PIN  GPIO_PIN_8    // D7 - output

#define ECHO_PORT GPIOA
#define ECHO_PIN  GPIO_PIN_9    // D8 - input

// I2C1
#define I2C_PORT    GPIOB
#define I2C_SCL_PIN GPIO_PIN_8  // D15
#define I2C_SDA_PIN GPIO_PIN_9  // D14

// HAL handles
extern I2C_HandleTypeDef hi2c1;
extern TIM_HandleTypeDef htim2;

// Hardware initialization
void gpio_init(void);
void i2c_init(void);
void timer2_init(void);

// Ultrasonic sensor
void delay_us(uint32_t us);
void sensor_trigger(void);
bool sensor_read_distance_cm(uint32_t* distance_cm);

// Send one command byte to the Mega
HAL_StatusTypeDef i2c_send_command(uint8_t command);