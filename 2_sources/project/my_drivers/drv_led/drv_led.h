#ifndef __DRV_LED__H
#define __DRV_LED__H

#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>

#define LED1_PIN GET_PIN(C, 0)

void drv_led_init(void);
void drv_led_switch(uint8_t state);

#endif

