#ifndef EVENT_TASK__H
#define EVENT_TASK__H
#include <rtthread.h>

extern rt_thread_t event_process_handler;
void event_process_task(void *params);

#endif

