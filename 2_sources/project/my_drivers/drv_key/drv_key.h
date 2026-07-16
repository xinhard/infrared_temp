#ifndef __DRV_KEY__H
#define __DRV_KEY__H

#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>


#define KEY1_PIN 	GET_PIN(B, 12)
#define KEY2_PIN 	GET_PIN(B, 13)
#define KEY3_PIN 	GET_PIN(A, 2)
#define KEY4_PIN 	GET_PIN(A, 1)

#define KEY_TICK_MS     (5)
//°´¼ü¶ÓÁÐ
extern rt_mq_t key_queue;

typedef enum _key_val {
	KEY_UP_CLICK = 1,
	KEY_ENTER_CLICK,
	KEY_DOWN_CLICK,
	KEY_MEASURE_TEMP_CLICK,
	KEY_MEASURE_TEMP_LONG_PRES,
	KEY_VALUE_END,
}key_value;


void drv_key_init(void);


#endif
