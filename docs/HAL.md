# HAL syntax for the NUCLEO-F401RE

These are individual syntax examples, not a complete program. Names like
`hi2c1`, `htim2`, `address`, and `command` are variables you define.

## First lines and function syntax

| Syntax | Meaning |
| --- | --- |
| `#include "stm32f4xx_hal.h"` | HAL types, macros and functions on the STM32 |
| `#include "LedProtocol.h"` | Your shared header, available to either board |
| `int main(void)` | STM32 entry point signature |
| `void gpio_init(void);` | Declare a function; the semicolon ends the declaration |
| `gpio_init();` | Call that function; do not put the return type or void here |
| `HAL_Init();` | Initialize HAL and its default time base, not your GPIO or I2C pins |

PlatformIO supplies the HAL library, not CubeMX-generated initialization
functions. With the default HAL time base, your C++ interrupt handler needs
the signature `extern "C" void SysTick_Handler(void)` and must call
`HAL_IncTick();` each millisecond for HAL delays and timeouts to advance.

## GPIO

| Syntax | Purpose |
| --- | --- |
| `__HAL_RCC_GPIOA_CLK_ENABLE();` | Enable the clock for port A |
| `__HAL_RCC_GPIOB_CLK_ENABLE();` | Enable the clock for port B |
| `GPIO_InitTypeDef pin = {};` | Start a zero-initialized pin configuration |
| `pin.Pin`, `pin.Mode`, `pin.Pull`, `pin.Speed`, `pin.Alternate` | Fields to fill in before initialization |
| `HAL_GPIO_Init(GPIOA, &pin);` | Apply a configuration to port A |
| `HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_SET);` | Drive PA8 high; use `GPIO_PIN_RESET` for low |
| `HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_9)` | Read PA9; returns `GPIO_PIN_SET` or `GPIO_PIN_RESET` |

Nucleo D7 = PA8 (TRIG), D8 = PA9 (ECHO). Use a voltage divider for a 5V
sensor's ECHO signal. For I2C1 use port B: D15 = PB8 (SCL), D14 = PB9 (SDA).
Look up `GPIO_MODE_AF_OD` and `GPIO_AF4_I2C1` for these two pins.

## I2C controller

| Syntax | Purpose |
| --- | --- |
| `__HAL_RCC_I2C1_CLK_ENABLE();` | Enable I2C1 |
| `I2C_HandleTypeDef hi2c1 = {};` | Create a handle (a structure holding the peripheral settings and state) |
| `hi2c1.Instance`, `hi2c1.Init.ClockSpeed`, `hi2c1.Init.AddressingMode` | Examples of settings to fill in |
| `HAL_I2C_Init(&hi2c1)` | Apply your settings after configuring the pins and clocks |
| `HAL_I2C_IsDeviceReady(&hi2c1, address << 1, trials, timeoutMs)` | Check whether the receiver acknowledges its address |
| `HAL_I2C_Master_Transmit(&hi2c1, address << 1, &command, 1, timeoutMs)` | Send one byte; command must be a uint8_t variable |

`&` gives HAL the address of a variable. `address << 1` shifts the 7-bit
I2C address for STM32 HAL. Use the original unshifted address on the Mega.
Check the return status: `HAL_OK`, `HAL_ERROR`, `HAL_BUSY`, or `HAL_TIMEOUT`.

## Timing an ultrasonic echo

| Syntax | Purpose |
| --- | --- |
| `HAL_Delay(ms)` | Wait in milliseconds, not microseconds |
| `HAL_GetTick()` | Read elapsed milliseconds with the default HAL tick |
| `__HAL_RCC_TIM2_CLK_ENABLE();` | Enable the timer clock |
| `TIM_HandleTypeDef htim2 = {};` | Create a timer handle |
| `htim2.Instance`, `htim2.Init.Prescaler`, `htim2.Init.Period` | Timer selection, clock divider and wrap point |
| `HAL_TIM_Base_Init(&htim2)` | Apply the timer settings |
| `HAL_TIM_Base_Start(&htim2)` | Start counting |
| `__HAL_TIM_GET_COUNTER(&htim2)` | Read the current timer count |

A 1 MHz counter ticks once per microsecond. A 10 microsecond trigger is
not a 10 millisecond delay. Put a timeout on each wait for an echo edge.

## Mega side (Arduino, not STM32 HAL)

- Headers: `#include <Arduino.h>` and `#include <Wire.h>`.
- Entry points: `void setup()` and `void loop()`.
- I2C: `Wire.begin(address)`, `Wire.onReceive(callback)`, `Wire.available()`, `Wire.read()`.
- The receive callback takes an `int` byte count and returns `void`.
- LED: `pinMode(LED_BUILTIN, OUTPUT)`, `digitalWrite(LED_BUILTIN, state)`, `millis()`.
- The Mega 2560 uses D20 (SDA) and D21 (SCL). Connect the boards' grounds.
