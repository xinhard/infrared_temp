#include "event_task.h"
#include "app.h"
#include "drv_buzzer.h"

static rt_thread_t event_process_handler = RT_NULL;

void event_process_task(void *params)
{
    uint32_t rec_event_val;
    rt_ssize_t ret;
    while (1)
    {
       //等待事件队列
        ret = rt_mq_recv(g_event_proc_queue,&rec_event_val,sizeof(uint32_t),RT_WAITING_FOREVER);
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

static int event_thread_init(void)
{
	int res = 0;
	g_event_proc_queue = rt_mq_create("event queue",sizeof(uint32_t),10,RT_IPC_FLAG_PRIO);
    if(g_event_proc_queue == RT_NULL)
	{
		rt_kprintf("create g_event_proc_queue ERROR\n");
		return -1;
	}	
	
    event_process_handler = rt_thread_create("event task",event_process_task,RT_NULL,512,13,5);
    if(event_process_handler != RT_NULL)
    {
        rt_thread_startup(event_process_handler);
    }
    else
    {
        rt_kprintf("create event_process_handler ERROR\n");
		return -2;
    }	
	
	return res;
}
INIT_APP_EXPORT(event_thread_init);


