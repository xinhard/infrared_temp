#include "lv_conf.h"

#include <lvgl.h>

#include <rtthread.h>
#include <rtdevice.h>


#define DBG_TAG    "LVGL.port.indev"
#define DBG_LVL    DBG_INFO
#include <rtdbg.h>

/* Add the include file of the package you are using */
#include "drv_key.h"
#include "drv_buzzer.h"
#include "mlx90614.h"
#include "easyflash.h"

#define KEY_UP 	    LV_KEY_UP
#define KEY_DOWN    LV_KEY_DOWN
#define KEY_ENTER   LV_KEY_ENTER
#define KEY_CANCEL  LV_KEY_ESC


lv_indev_t * kb_indev;
//rt_device_t touch_dev;
struct rt_touch_data *read_data;
lv_group_t *g_key_group = NULL;



extern uint8_t screen_page_flag; // 0=main screen, 1=menu screen
extern float   g_obj_temp;
extern int     g_measure_count;

extern rt_mq_t event_proc_queue;

extern void menu_key_handler(uint8_t key);
extern void switch_to_menu_screen(void);
extern void main_screen_update(void);


static void input_read(lv_indev_drv_t *indev_drv, lv_indev_data_t *data)
{
	uint8_t key_value;
	uint8_t lv_keyboard;
    uint32_t event_val;
    
	rt_ssize_t ret = rt_mq_recv(key_queue,&key_value,1,0);
	if(ret >= 0)
	{
        if(screen_page_flag == 1)
        {
            if(key_value == KEY_UP_CLICK || key_value == KEY_DOWN_CLICK || key_value == KEY_ENTER_CLICK)
            {
                data->state = LV_INDEV_STATE_PRESSED;
                if(key_value == KEY_UP_CLICK)
                {
                    data->key = LV_KEY_UP;
                    lv_keyboard = 0;
                }
                else if(key_value == KEY_ENTER_CLICK)
                {
                    data->key = LV_KEY_ENTER;
                    lv_keyboard = 2;
                }
                else if(key_value == KEY_DOWN_CLICK)
                {
                    data->key = LV_KEY_DOWN;
                    lv_keyboard = 1;
                }
                // rt_kprintf("key_value = %d\n",key_value);		
                //������������	
                menu_key_handler(lv_keyboard);
            
            }
        }
        else
        {
            if(key_value == KEY_MEASURE_TEMP_CLICK)
            {
                // rt_kprintf("KEY_MEASURE_TEMP_CLICK\n");
                float temp =  get_temp();
                //更新全局参数
                g_obj_temp = temp;
                g_measure_count++;
                //测温次数写入nor flash中
                EfErrCode err_code =  ef_set_env_blob("temp_count", &g_measure_count, sizeof(g_measure_count));
                if(err_code != EF_NO_ERR)
                {
                    rt_kprintf("ef_set_env_blob  temp_count ERROR.\n");
                }
                //更新主页面：测温，温度单位，测温次数，发射率
                main_screen_update();
            }
            else if(key_value == KEY_MEASURE_TEMP_LONG_PRES)
            {
                // rt_kprintf("KEY_MEASURE_TEMP_LONG_PRES\n");
            }
            else if(key_value == KEY_ENTER_CLICK)
            {
                screen_page_flag = 1; //进入菜单页面
                switch_to_menu_screen();
                // rt_kprintf("KEY_ENTER_CLICK into menu screen\n");
            }


        }
       event_val = 1;
       rt_err_t ret =  rt_mq_send(event_proc_queue,&event_val,sizeof(event_val));
       if(ret != RT_EOK)
       {
            rt_kprintf("send event_proc_queue ERROR.\n");
       }
        // buzzer_short_beep(); //蜂鸣器短叫
	}
	else
	{
		data->state = LV_INDEV_STATE_RELEASED;
		data->key = 0;
	}
	
}

void lv_port_indev_init(void)
{
    static lv_indev_drv_t indev_drv;
	//������
	g_key_group = lv_group_create();
	lv_group_set_default(g_key_group);
	
    lv_indev_drv_init(&indev_drv);   /*Basic initialization*/
    indev_drv.type = LV_INDEV_TYPE_KEYPAD;
    indev_drv.read_cb = input_read;

    /*Register the driver in LVGL and save the created input device object*/
    kb_indev = lv_indev_drv_register(&indev_drv);
	if(kb_indev == NULL)
	{
		rt_kprintf("failed to register keyboard input device. \n");
	}
	else
	{
		rt_kprintf("Keyboard input device registerd successfully\n");
	}
	//������
	lv_indev_set_group(kb_indev,g_key_group);
}
