#ifndef __DRV_BUZZER__H
#define __DRV_BUZZER__H
#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>


#define BEEP_PIN    GET_PIN(B, 9)



void drv_buzzer_init(void);
void buzzer_switch(uint8_t state);
void buzzer_power_on(void);
void buzzer_set_volume(int volume);
void buzzer_short_beep(void);
#endif


