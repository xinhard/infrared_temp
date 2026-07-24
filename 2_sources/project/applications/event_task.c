#include "event_task.h"

#include "app.h"


rt_thread_t event_process_handler = RT_NULL;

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

