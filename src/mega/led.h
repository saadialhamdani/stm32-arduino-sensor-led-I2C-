#pragma once
#include <Arduino.h>
#include <Wire.h>
#include "LedProtocol.h"

constexpr uint8_t LED_PIN = 6U;
constexpr uint32_t BLINK_INTERVAL_MS = 250U;

// Hardware initialization
void led_init(void);
void i2c_receiver_init(void);

// I2C receive callback
void receive_command(int byte_count);

// LED control
void led_off(void);
void led_update(void);