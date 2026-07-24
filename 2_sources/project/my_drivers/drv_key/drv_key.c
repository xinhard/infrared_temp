#include "drv_key.h"
#include "multi_button.h"
#include "app.h"

static struct button key1;	//�˵�ȷ�ϰ���
static struct button key2;	//��
static struct button key3;	//���°���
static struct button key4;	//��

//��������



//��ʱ�����ƿ�
static struct rt_timer key_timer;


static uint8_t read_key1(void)
{
	uint8_t res = 0;
	res = rt_pin_read(KEY1_PIN);
	return res;
}

static uint8_t read_key2(void)
{
	uint8_t res = 0;
	res = rt_pin_read(KEY2_PIN);
	return res;
}
static uint8_t read_key3(void)
{
	uint8_t res = 0;
	res = rt_pin_read(KEY3_PIN);
	return res;
}
static uint8_t read_key4(void)
{
	uint8_t res = 0;
	res = rt_pin_read(KEY4_PIN);
	return res;
}

static void key1_click_handler(void *btn)
{
//	rt_kprintf("key1_click_handler   ENTER\n");
	uint8_t key_value = KEY_UP_CLICK;
	rt_err_t ret;
	ret = rt_mq_send(g_key_queue,&key_value,sizeof(key_value));
	if(ret != RT_EOK)
	{
		rt_kprintf("rt_mq_send  KEY_UP_CLICK ERROR\n");
	}
}

static void key2_click_handler(void *btn)
{
//	rt_kprintf("key2_click_handler   DOWN\n");
	uint8_t key_value = KEY_ENTER_CLICK;
	rt_err_t ret;
	ret = rt_mq_send(g_key_queue,&key_value,sizeof(key_value));
	if(ret != RT_EOK)
	{
		rt_kprintf("rt_mq_send  KEY_ENTER_CLICK ERROR\n");
	}	
	
}
static void key3_click_handler(void *btn)
{
//	rt_kprintf("key3_click_handler   Measure Temp click\n");
	uint8_t key_value = KEY_DOWN_CLICK;
	rt_err_t ret;
	ret = rt_mq_send(g_key_queue,&key_value,sizeof(key_value));
	if(ret != RT_EOK)
	{
		rt_kprintf("rt_mq_send  KEY_DOWN_CLICK ERROR\n");
	}	
}

static void key4_long_press_handler(void *btn)
{
//	rt_kprintf("key4_long_press_handler  Measure Temp long pres\n");
	uint8_t key_value = KEY_MEASURE_TEMP_LONG_PRES;
	rt_err_t ret;
	ret = rt_mq_send(g_key_queue,&key_value,sizeof(key_value));
	if(ret != RT_EOK)
	{
		rt_kprintf("rt_mq_send  KEY_MEASURE_TEMP_LONG_PRES ERROR\n");
	}	
}

static void key4_click_handler(void *btn)
{
//	rt_kprintf("key4_click_handler   UP\n");
	uint8_t key_value = KEY_MEASURE_TEMP_CLICK;
	rt_err_t ret;
	ret = rt_mq_send(g_key_queue,&key_value,sizeof(key_value));
	if(ret != RT_EOK)
	{
		rt_kprintf("rt_mq_send  KEY_MEASURE_TEMP_CLICK ERROR\n");
	}	
}

static void key_timer_callback(void *args)
{
	button_ticks();
}

void drv_key_init(void)
{
	rt_err_t res;
	rt_pin_mode(KEY1_PIN,PIN_MODE_INPUT_PULLUP);	
	rt_pin_mode(KEY2_PIN,PIN_MODE_INPUT_PULLUP);	
	rt_pin_mode(KEY3_PIN,PIN_MODE_INPUT_PULLUP);	
	rt_pin_mode(KEY4_PIN,PIN_MODE_INPUT_PULLUP);	
	button_init(&key1,read_key1,0);
	button_attach(&key1,SINGLE_CLICK,key1_click_handler);

	button_init(&key2,read_key2,0);
	button_attach(&key2,SINGLE_CLICK,key2_click_handler);

	button_init(&key3,read_key3,0);
	button_attach(&key3,SINGLE_CLICK,key3_click_handler);
	

	button_init(&key4,read_key4,0);
	button_attach(&key4,SINGLE_CLICK,key4_click_handler);
	button_attach(&key4,LONG_PRESS_START,key4_long_press_handler);

	button_start(&key1);
	button_start(&key2);
	button_start(&key3);
	button_start(&key4);
	//��������
	g_key_queue = rt_mq_create("key queue",sizeof(uint8_t),10,RT_IPC_FLAG_PRIO);
	if(g_key_queue == RT_NULL)
	{
		rt_kprintf("create g_key_queue ERROR\n");
	}
	
	//��ʼ����ʱ��
	rt_timer_init(&key_timer,"key_timer",key_timer_callback,RT_NULL,KEY_TICK_MS,RT_TIMER_FLAG_PERIODIC);
	res = rt_timer_start(&key_timer);
	if(res != RT_EOK)
	{
		rt_kprintf("rt_timer_start(&key_timer) ERROR\n");
	}
	rt_kprintf("drv_key_init OK\n");
}








