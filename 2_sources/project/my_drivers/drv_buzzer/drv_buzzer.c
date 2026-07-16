#include "drv_buzzer.h"

static int buzzer_volume = 1; // 音量值，0表示静音,1~4表示不同的音量等级


void drv_buzzer_init(void)
{
	rt_pin_mode(BEEP_PIN,PIN_MODE_OUTPUT);
	rt_pin_write(BEEP_PIN,PIN_LOW);
}

void buzzer_switch(uint8_t state)
{
	state &= 0x01;
	if(state)
		rt_pin_write(BEEP_PIN,PIN_HIGH);
	else
		rt_pin_write(BEEP_PIN,PIN_LOW);
}
void buzzer_power_on(void)
{
	buzzer_switch(1);
	rt_thread_mdelay(100);
	buzzer_switch(0);
}

/**
 * @brief 设置蜂鸣器音量
 * @param volume 音量值，范围为0-4，0表示静音
 * @return None
 */
void buzzer_set_volume(int volume)
{

    if(volume > 4)
    {
        volume = 4; // 限制音量范围
    }
    buzzer_volume = volume; // 更新全局音量值
}

void buzzer_short_beep(void)
{
    static uint8_t current_volume = 0; // 当前音量延时值
    if(buzzer_volume == 0)
    {
        buzzer_switch(0);
        return ;
    }

    current_volume = buzzer_volume*30;
    buzzer_switch(1);
    rt_thread_mdelay(current_volume);
    buzzer_switch(0);
}

//static void buzzer_on(void)
//{
//	rt_pin_write(BEEP_PIN,PIN_HIGH);
//}

//static void buzzer_off(void)
//{
//	rt_pin_write(BEEP_PIN,PIN_LOW);
//}


