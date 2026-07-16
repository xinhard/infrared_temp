#ifndef DRV_LCD__H
#define DRV_LCD__H

#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>

void lcd_bl_init(void);
void set_pwm_percent_param(uint8_t pwm_percent);


#endif

