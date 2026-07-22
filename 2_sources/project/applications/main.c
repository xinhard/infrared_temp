/*
 * Copyright (c) 2006-2022, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2026-01-08     ShiHongChao  first implementation
 */

#include <stdio.h>
#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>

#include "drv_led.h"
#include "drv_buzzer.h"
#include "drv_power.h"
#include "drv_key.h"
#include "multi_button.h"
#include "max17048g.h"
#include "fal.h"
#include "mlx90614.h"

#include "drv_lcd.h"

#include "drv_key.h"
#include "sfud.h"
#include "dev_spi_flash.h"
#include "easyflash.h"
#include <stdlib.h>
static rt_thread_t key_task_handle = RT_NULL;
//按键处理任务
void key_process_task(void *params);

/* 事件处理任务 */
static rt_thread_t event_process_handler = RT_NULL;
void event_process_task(void *params);
rt_mq_t event_proc_queue;

static int fal_test(void);
static int system_boot_times_read(void);
static int read_sys_norflash_params(void);
//extern 全局变量
extern int  g_emissivity;               // 发射率 (存储为整数，显示时除以100)
extern int  g_backlight;                // 背光 1~10
extern int  g_temp_unit;                // 0=C, 1=℉
extern int  g_high_alarm;               // 高温报警
extern int  g_low_alarm;                // 低温报警
extern int  g_volume;                   // 音量 0~4
extern int  g_boot_count;               // 开机次数
extern int  g_measure_count;            // 测温次数

int main(void)
{
//	fdb_err_t result;
	drv_led_init();
	drv_buzzer_init();
	drv_power_init();
	drv_key_init();
	max17048g_init();
	init_mlx90614();

    // bsp_spi_flash_init();
	fal_init();
	// fal_test();
	lcd_bl_init();
	buzzer_power_on();
	easyflash_init();
//	key_task_handle = rt_thread_create("key_task",key_process_task,RT_NULL,512,12,5);
//	if(key_task_handle != RT_NULL)
//		rt_thread_startup(key_task_handle);
//	else
//		rt_kprintf("create key_task_handle ERROR\n");
	event_proc_queue = rt_mq_create("event queue",sizeof(uint32_t),10,RT_IPC_FLAG_PRIO);
    if(event_proc_queue == RT_NULL)
	{
		rt_kprintf("create event_proc_queue ERROR\n");
	}
    event_process_handler = rt_thread_create("event task",event_process_task,RT_NULL,512,13,5);
    if(event_process_handler != RT_NULL)
    {
        rt_thread_startup(event_process_handler);
    }
    else
    {
        rt_kprintf("create event_process_handler ERROR\n");
    }
    // ef_del_env("iap_need_copy_app");
    // ef_del_env("iap_need_crc32_check");
    // ef_del_env("iap_copy_app_size");
    // ef_del_env("stop_in_bootloader");
    // ef_env_set_default();
    ef_print_env();
    read_sys_norflash_params();
    system_boot_times_read();  //读取开机次数，加1写到Flash中。
    
	rt_kprintf("infrared temperature measurement system start...\n");
    while (1)
    {
        drv_led_switch(ON);
        rt_thread_mdelay(500);
        drv_led_switch(OFF);
        rt_thread_mdelay(500);
		
    }

//    return RT_EOK;
}



extern void menu_key_handler(uint8_t key);

//按键处理任务
void key_process_task(void *params)
{
	uint8_t key_event;
	rt_ssize_t res;
	uint8_t lv_keyboard;
	while(1)
	{
		//读取按键队列
		res = rt_mq_recv(key_queue,&key_event,sizeof(key_event),RT_WAITING_FOREVER);
		rt_kprintf("key_event = %d\n",key_event);
		if(res > 0)
		{
			//如果有按键按下
			if(key_event >= KEY_UP_CLICK && key_event < KEY_VALUE_END)
			{
				//处理菜单页面
				if(key_event == KEY_UP_CLICK || key_event == KEY_DOWN_CLICK || key_event == KEY_ENTER_CLICK)
				{
					if(key_event == KEY_UP_CLICK)
						lv_keyboard = 0;
					else if(key_event == KEY_DOWN_CLICK)
						lv_keyboard = 1;
					else if(key_event == KEY_ENTER_CLICK)
						lv_keyboard = 2;
					rt_kprintf("lv_keyboard = %d\n",lv_keyboard);
					//处理按键任务	
//					menu_key_handler(lv_keyboard);
					
				}
				
				
				
			}
			
		}

	
	}

}



void event_process_task(void *params)
{
    uint32_t rec_event_val;
    rt_ssize_t ret;
    while (1)
    {
       //等待事件队列
        ret = rt_mq_recv(event_proc_queue,&rec_event_val,sizeof(uint32_t),RT_WAITING_FOREVER);
        if(ret > 0)
        {
            //判断指定分支
            if(rec_event_val == 1) //蜂鸣器短叫
            {
                buzzer_short_beep();
            }
            //处理事件

        }

    }
    
}




#if 1
static int system_boot_times_read(void)
{
    uint32_t sys_boot_times = 1;
    uint32_t len = 0;
    int res = 0;
    // size_t res;
    // EfErrCode ef_res;
    char buffer[4];
    ef_get_env_blob("boot_count", NULL, 0, &len);
    // log_i("sys_boot_times len = %d", len);
    if (len == 0)
    {
        sprintf(buffer, "%d", sys_boot_times);
        ef_set_env_blob("boot_count", &buffer, sizeof(buffer));
        rt_kprintf("sys_boot_times = %d\n", sys_boot_times);
    }
    else
    {
        ef_get_env_blob("boot_count", buffer, sizeof(buffer), &len);
        // sys_boot_times = atoi(buffer);
        memcpy(&sys_boot_times,buffer,sizeof(buffer));
        rt_kprintf("read sys_boot_times = %d\n", sys_boot_times);
        sys_boot_times++;
        // sprintf(buffer, "%d", sys_boot_times);
        ef_set_env_blob("boot_count", &sys_boot_times, sizeof(sys_boot_times));
        
    }
    return res;
}
#endif

//读取外部Flash存储的参数
static int read_sys_norflash_params(void)
{
    int res = 0;
    char buffer[4];
    uint32_t len = 0;
    rt_kprintf("read sys params:\n");
    ef_get_env_blob("emit_val", buffer, sizeof(buffer), &len);
    if(len > 0)
    {
        memcpy(&g_emissivity,buffer,sizeof(buffer));
        rt_kprintf("read g_emissivity = %d\n", g_emissivity);   
    }
    ef_get_env_blob("bl_val", buffer, sizeof(buffer), &len);
    if(len > 0)
    {
        memcpy(&g_backlight,buffer,sizeof(buffer));
        rt_kprintf("read g_backlight = %d\n", g_backlight);   
    }
    ef_get_env_blob("is_fah", buffer, sizeof(buffer), &len);
    if(len > 0)
    {
        memcpy(&g_temp_unit,buffer,sizeof(buffer));
        rt_kprintf("read g_temp_unit = %d\n", g_temp_unit);   
    }
    ef_get_env_blob("high_war_val", buffer, sizeof(buffer), &len);
    if(len > 0)
    {
        memcpy(&g_high_alarm,buffer,sizeof(buffer));
        rt_kprintf("read g_high_alarm = %d\n", g_high_alarm);   
    }
    ef_get_env_blob("low_war_val", buffer, sizeof(buffer), &len);
    if(len > 0)
    {
        memcpy(&g_low_alarm,buffer,sizeof(buffer));
        rt_kprintf("read g_low_alarm = %d\n", g_low_alarm);   
    }
    ef_get_env_blob("volume_val", buffer, sizeof(buffer), &len);
    if(len > 0)
    {
        memcpy(&g_volume,buffer,sizeof(buffer));
        rt_kprintf("read g_volume = %d\n", g_volume);   
    }
    ef_get_env_blob("boot_count", buffer, sizeof(buffer), &len);
    if(len > 0)
    {
        memcpy(&g_boot_count,buffer,sizeof(buffer));
        rt_kprintf("read g_boot_count = %d\n", g_boot_count);   
    }
    ef_get_env_blob("temp_count", buffer, sizeof(buffer), &len);
    if(len > 0)
    {
        memcpy(&g_measure_count,buffer,sizeof(buffer));
        rt_kprintf("read g_measure_count = %d\n", g_measure_count);   
    }
     
    return res;
}






#define BUFFER_SIZE            1024
uint8_t buffer[BUFFER_SIZE] =  {0};
#define WRITE_BUFFER_SIZE      (1024*5)
uint8_t write_buffer[WRITE_BUFFER_SIZE] = {0};

static int fal_test(void)
{
	int res = 0;
	
	const struct fal_partition *onchip_part =  fal_partition_find("flashdb");
	if(onchip_part != NULL)
	{
		//擦除指定地址数据
		int res =  fal_partition_erase(onchip_part,0,WRITE_BUFFER_SIZE);
		if(res != WRITE_BUFFER_SIZE)
		{
			rt_kprintf("erase ERROR\n");
		}
		for(uint32_t j = 0;j < WRITE_BUFFER_SIZE;j++)
		{
			write_buffer[j] = j;
		}
		int write_len = fal_partition_write(onchip_part,0,write_buffer,WRITE_BUFFER_SIZE);
		if(write_len < 0)
		{
			rt_kprintf("write_buffer ERROR\n");
		}
		int read_len =  fal_partition_read(onchip_part,0,buffer,BUFFER_SIZE);
		for(int i = 0;i < BUFFER_SIZE;i++)
		{
			printf("0x%02x \n",buffer[i]);
		}
		rt_kprintf("\r");
		// uint32_t *arr = (uint32_t *)write_buffer;
		// printf("buffer arr:0x%08x\r\n",*arr);
		// printf("addr 0x08020000 value:0x%08x\r\n",*(volatile uint32_t *)0x08020000);

		
	}
	else
	{
		rt_kprintf("%s not found!\n","flashdb");
	}	
	
	return res;
}


#ifdef BSP_USING_HWTIMER
/* hwtimer callback function */
static rt_err_t hwtimer_test_cb(rt_device_t dev, rt_size_t size)
{
    rt_kprintf("this is hwtimer timeout callback fucntion!\n");
    rt_kprintf("tick is :%d !\n", rt_tick_get());

    return 0;
}

#define HWTIMER_DEV_NAME "timer13"

/* hwtimer test */
static void hwtimer_test(void)
{
    rt_err_t ret = RT_EOK;
    rt_hwtimerval_t timeout_s;      /* 定时器超时值 */
    rt_device_t hw_dev = RT_NULL;   /* 定时器设备句柄 */
    rt_hwtimer_mode_t mode;         /* 定时器模式 */
    rt_uint32_t freq = 10000;               /* 计数频率 */

    /* 查找定时器设备 */
    hw_dev = rt_device_find(HWTIMER_DEV_NAME);
    if (hw_dev == RT_NULL)
    {
        rt_kprintf("hwtimer sample run failed! can't find %s device!\n", HWTIMER_DEV_NAME);
        return;
    }

    /* 以读写方式打开设备 */
    ret = rt_device_open(hw_dev, RT_DEVICE_OFLAG_RDWR);
    if (ret != RT_EOK)
    {
        rt_kprintf("open %s device failed!\n", HWTIMER_DEV_NAME);
        return;
    }

    /* 设置超时回调函数 */
    rt_device_set_rx_indicate(hw_dev, hwtimer_test_cb);

    /* 设置计数频率(若未设置该项，默认为1Mhz 或 支持的最小计数频率) */
    rt_device_control(hw_dev, HWTIMER_CTRL_FREQ_SET, &freq);
    /* 设置模式为周期性定时器（若未设置，默认是HWTIMER_MODE_ONESHOT）*/
    mode = HWTIMER_MODE_PERIOD;
    ret = rt_device_control(hw_dev, HWTIMER_CTRL_MODE_SET, &mode);
    if (ret != RT_EOK)
    {
        rt_kprintf("set mode failed! ret is :%d\n", ret);
        return;
    }

    /* 设置定时器超时值为5s并启动定时器 */
    timeout_s.sec = 5;      /* 秒 */
    timeout_s.usec = 0;     /* 微秒 */
    if (rt_device_write(hw_dev, 0, &timeout_s, sizeof(timeout_s)) != sizeof(timeout_s))
    {
        rt_kprintf("set timeout value failed\n");
        return;
    }
}
MSH_CMD_EXPORT(hwtimer_test, hwtimer test);
#endif //BSP_USING_HWTIMER

#ifdef BSP_USING_PWM

/* pwm test */
static void pwm_test(void)
{
    rt_err_t ret = RT_EOK;
    struct rt_device_pwm *pwm2 = RT_NULL, *pwm8 = RT_NULL, *pwm1 = RT_NULL, *pwm4 = RT_NULL;
    rt_uint32_t period = 1000;      /* 周期 */
    rt_uint32_t pulse = 500;        /* 占空比 */

    /* 查找PWM设备 */
    pwm2 = (struct rt_device_pwm *)rt_device_find("pwm2");
    if (pwm2 == RT_NULL)
    {
        rt_kprintf("pwm sample run failed! can't find %s device!\n", "pwm2");
        return;
    }
    rt_pwm_set(pwm2, 3, period, pulse);
    rt_pwm_enable(pwm2, 3);
    rt_pwm_set(pwm2, 4, period, pulse);
    rt_pwm_enable(pwm2, 4);

    pwm8 = (struct rt_device_pwm *)rt_device_find("pwm8");
    rt_pwm_set(pwm8, 2, period, pulse);
    rt_pwm_enable(pwm8, 2);

    pwm1 = (struct rt_device_pwm *)rt_device_find("pwm1");
    rt_pwm_set(pwm1, 3, period, pulse);
    rt_pwm_enable(pwm1, 3);

    pwm4 = (struct rt_device_pwm *)rt_device_find("pwm4");
    rt_pwm_set(pwm4, 1, period, pulse);
    rt_pwm_enable(pwm4, 1);
    rt_pwm_set(pwm4, 2, period, pulse);
    rt_pwm_enable(pwm4, 2);
}
MSH_CMD_EXPORT(pwm_test, pwm test);
#endif // BSP_USING_PWM
