#include "app.h"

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
uint8_t g_screen_page_flag = 0;       // 0=main screen, 1=menu screen





