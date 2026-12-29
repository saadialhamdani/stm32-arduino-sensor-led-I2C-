#include "LedProtocol.h"
#include "Led.h"

void setup()
{
    led_init();

}

void loop()
{
     led_update();
}