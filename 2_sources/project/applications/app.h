#ifndef APP__H
#define APP__H
#include <rtthread.h>
#include <stdint.h>

typedef enum _ui_page{
    MAIN_PAGE,
    MENU_PAGE,
}UI_PAGE;

extern int  g_emissivity;                // 发射率 (存储为整数，显示时除以100)
extern int  g_backlight;                 // 背光 1~10
extern int  g_temp_unit;                 // 0=C, 1=℉
extern int  g_high_alarm;                // 高温报警
extern int  g_low_alarm;                 // 低温报警
extern int  g_volume;                    // 音量 0~4
extern int  g_boot_count;                // 开机次数
extern int  g_measure_count;             // 测温次数
extern char g_version_str[16];           // 版本
extern float g_obj_temp;                 //目标温度
extern uint8_t g_screen_page_flag;       // 0=main screen, 1=menu screen

extern rt_mq_t g_event_proc_queue;
extern rt_mq_t g_key_queue;

int system_boot_times_read(void);
//读取外部Flash存储的参数
int read_sys_norflash_params(void);
#endif
