#include "app.h"
#include <stdio.h>
#include <string.h>
#include "easyflash.h"
/* 项目全局变量定义 --------------------------------------------------------------------------- */
int  g_emissivity = 95;               // 发射率 (存储为整数，显示时除以100)
int  g_backlight = 9;                 // 背光 1~10
int  g_temp_unit = 0;                 // 0=C, 1=℉
int  g_high_alarm = 38;               // 高温报警
int  g_low_alarm = 35;                // 低温报警
int  g_volume = 1;                    // 音量 0~4
int  g_boot_count = 102;              // 开机次数
int  g_measure_count = 0;             // 测温次数
char g_version_str[16] = "V1.0.0";    // 版本
float g_obj_temp = 0.0f;              //目标温度
uint8_t g_screen_page_flag = MAIN_PAGE;       // 0=main screen, 1=menu screen

rt_mq_t g_event_proc_queue;
rt_mq_t g_key_queue;

/* 公用函数实现 ------------------------------------------------------------------------------ */
//读取并写入开机次数
int system_boot_times_read(void)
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

//读取外部Flash存储的参数
int read_sys_norflash_params(void)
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



