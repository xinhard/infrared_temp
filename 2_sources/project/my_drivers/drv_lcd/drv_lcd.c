#include "drv_lcd.h"

#define BACK_LIGHT_TICK    1
//#define PWM_DUTY_MAX       100  //10hz 闪烁严重
#define PWM_DUTY_MAX       10     //100hz  无闪烁
static struct rt_timer bl_timer;
static void bl_timer_callback(void *args);

static uint8_t set_pwm_percent;
static uint8_t pwm_cnt = 0;

void lcd_bl_init(void)
{
	rt_err_t ret;
	//创建定时器
	rt_timer_init(&bl_timer,"bl_timer",bl_timer_callback,RT_NULL,BACK_LIGHT_TICK,RT_TIMER_FLAG_PERIODIC);
	//开启定时器
	ret = rt_timer_start(&bl_timer);
	if(ret != RT_EOK)
	{
		rt_kprintf("rt_timer_start(&bl_timer) ERROR.\n");
		return ;
	} 
//	set_pwm_percent_param(10);
	set_pwm_percent_param(8);
//	set_pwm_percent_param(2);
//	set_pwm_percent_param(1); //有点轻微闪了，可能供电不足
}	

void set_pwm_percent_param(uint8_t pwm_percent)
{
	if(pwm_percent > 10)
		pwm_percent = 10;
	set_pwm_percent = pwm_percent;
}

static void bl_timer_callback(void *args)
{
	pwm_cnt++;
	if(pwm_cnt >= PWM_DUTY_MAX)
	{
		pwm_cnt = 0;
	}
	
	if(pwm_cnt < set_pwm_percent)
	{
		
		rt_pin_write(PKG_LCD_SPI_BLK_PIN_NUM, PIN_HIGH);    //高
	}
	else
	{

		rt_pin_write(PKG_LCD_SPI_BLK_PIN_NUM, PIN_LOW);		//低
	}
	
}


