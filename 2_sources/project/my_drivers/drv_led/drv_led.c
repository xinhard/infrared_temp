#include "drv_led.h"


void drv_led_init(void)
{
	rt_pin_mode(LED1_PIN, PIN_MODE_OUTPUT);
}


void drv_led_switch(uint8_t state)
{
	state &= 0x01;
	if(state)
		rt_pin_write(LED1_PIN, PIN_LOW);
	else
		rt_pin_write(LED1_PIN, PIN_HIGH);
}


