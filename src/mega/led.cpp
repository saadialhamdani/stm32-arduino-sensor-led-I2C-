#include "led.h"


void led_init(void){

    pinMode(LED_PIN, OUTPUT);
    led_off();

}
void i2c_receiver_init(void);


void receive_command(int byte_count);

// LED control
void led_off(void)
{
    digitalWrite(LED_PIN,LOW);
}
void led_update(void)
{
   static bool ledOn = false;
   static uint32_t lastToggle = 0U;
   uint32_t now = millis();

   if (now - lastToggle >= 250U)
   {
        ledOn = !ledOn;
        digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
        lastToggle = now;

   }

    

}