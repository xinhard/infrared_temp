/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: MIT
 *
 * Change Logs:
 * Date           Author       Notes
 * 2021-10-18     Meco Man     the first version
 * 2022-05-10     Meco Man     improve rt-thread initialization process
 */

#ifdef __RTTHREAD__

#include <lvgl.h>
#include <rtthread.h>

#define DBG_TAG    "LVGL"
#define DBG_LVL    DBG_INFO
#include <rtdbg.h>

#include "max17048g.h"
#include "gui_guider.h"
#include <stdio.h>
#include "app.h"
#include "drv_power.h"

#ifndef PKG_LVGL_THREAD_STACK_SIZE
#define PKG_LVGL_THREAD_STACK_SIZE 4096
#endif /* PKG_LVGL_THREAD_STACK_SIZE */

#ifndef PKG_LVGL_THREAD_PRIO
#define PKG_LVGL_THREAD_PRIO (RT_THREAD_PRIORITY_MAX*2/3)
#endif /* PKG_LVGL_THREAD_PRIO */
void lv_user_gui_init(void)
{

}


extern void lv_port_disp_init(void);
extern void lv_port_indev_init(void);
extern void lv_user_gui_init(void);

extern void gui_guider_setup(void);

extern void menu_create(void);
extern void switch_to_menu_screen(void);
/* 切换到主页面 */
extern void switch_to_main_screen(void);


void battery_ui_update_cb(lv_timer_t *timer);

static struct rt_thread lvgl_thread;

#ifdef rt_align
rt_align(RT_ALIGN_SIZE)
#else
ALIGN(RT_ALIGN_SIZE)
#endif
static rt_uint8_t lvgl_thread_stack[PKG_LVGL_THREAD_STACK_SIZE];

#if LV_USE_LOG
static void lv_rt_log(const char *buf)
{
    LOG_I(buf);
}
#endif /* LV_USE_LOG */

static void lvgl_thread_entry(void *parameter)
{
#if LV_USE_LOG
    lv_log_register_print_cb(lv_rt_log);
#endif /* LV_USE_LOG */
    lv_init();
    lv_port_disp_init();
    lv_port_indev_init();
    lv_user_gui_init();
	
	// gui_guider_setup();
	
	// menu_create();
    
    gui_guider_setup();
    // switch_to_main_screen();
    
    lv_timer_create(battery_ui_update_cb,500,NULL);  //定时器更新电量

    // rt_thread_mdelay(4000);       // 延时 4 秒，切换屏幕。
    // rt_kprintf("Switching to menu screen...\n");
    // switch_to_menu_screen();
    // rt_thread_mdelay(4000);       // 延时 4 秒，切换屏幕。
    // rt_kprintf("Switching back to main screen...\n");
    // switch_to_main_screen();
    // rt_thread_mdelay(4000);
    // rt_kprintf("Switching to menu screen again...\n");
    // switch_to_menu_screen();
    

    /* ֻ��ʾһ������ */
//    lv_obj_t *label = lv_label_create(lv_scr_act());
////	lv_obj_set_style_text_font(label, &lv_font_montserrat_24, 0);
//    lv_label_set_text(label, "Hello LVGL!");
//    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);  // ������ʾ


    /* ���� UI */
//    lv_obj_t *btn = lv_btn_create(lv_scr_act());           // ������ť
//    lv_obj_set_pos(btn, 70, 80);                           // ����λ��
//    lv_obj_set_size(btn, 100, 50);                         // ���ô�С
//    
//    lv_obj_t *label = lv_label_create(btn);                // �ڰ�ť�ϴ�����ǩ
//    lv_label_set_text(label, "Click Me");                  // ��������
    
    /*  ����һ����̬���� */
//    lv_obj_t *title = lv_label_create(lv_scr_act());       // ����Ļ�ϴ�����ǩ
//    lv_label_set_text(title, "Hello RT-Thread + LVGL!");   // ��������
//    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 20);          // ���ж���
	
    /* handle the tasks of LVGL */
    while(1)
    {
        lv_task_handler();
        rt_thread_mdelay(LV_DISP_DEF_REFR_PERIOD);
    }
}

static int lvgl_thread_init(void)
{
    rt_err_t err;

    err = rt_thread_init(&lvgl_thread, "LVGL", lvgl_thread_entry, RT_NULL,
           &lvgl_thread_stack[0], sizeof(lvgl_thread_stack), PKG_LVGL_THREAD_PRIO, 10);
    if(err != RT_EOK)
    {
        LOG_E("Failed to create LVGL thread");
        return -1;
    }
    rt_thread_startup(&lvgl_thread);

    return 0;
}
INIT_ENV_EXPORT(lvgl_thread_init);


void battery_ui_update_cb(lv_timer_t *timer)
{
    float bat_percent = 0.0f;
    uint32_t bat_val;
    char buf[16];
    if(g_screen_page_flag == MAIN_PAGE)  //只有在主页面才刷新
    {
        
        BAT_STATE bat_state =  get_bat_charge_state(); //读取充电状态
        POWER_SUPPLY power_sup =  get_power_supply_state(); //读取供电状态
        if(bat_state == BAT_CHARGING && power_sup == POWER_5V_SUPPLY) //绿色
        {
            // lv_obj_set_style_bg_color(guider_ui.main_screen_bar_battery, lv_color_make(0xff,0x00,0x00), LV_PART_MAIN|LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(guider_ui.main_screen_bar_battery, lv_color_make(0x00,0xff,0x00), LV_PART_INDICATOR|LV_STATE_DEFAULT);
        }
        else if(bat_state == BAT_CHARGE_COMPLETE && power_sup == POWER_5V_SUPPLY) //默认颜色
        {
            // lv_obj_set_style_bg_color(guider_ui.main_screen_bar_battery, lv_color_hex(0x2a2f34), LV_PART_MAIN|LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(guider_ui.main_screen_bar_battery, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_DEFAULT);
        }
        else if(power_sup == POWER_BAT_SUPPLY)  //默认颜色
        {
            // lv_obj_set_style_bg_color(guider_ui.main_screen_bar_battery, lv_color_hex(0x2a2f34), LV_PART_MAIN|LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(guider_ui.main_screen_bar_battery, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_DEFAULT);
        }
        //读取电量
        bat_percent = get_soc();
        bat_val = (uint32_t)bat_percent; 
        lv_bar_set_value(guider_ui.main_screen_bar_battery, bat_val, LV_ANIM_OFF); //更新进度
        snprintf(buf,sizeof(buf),"%d",bat_val);
        lv_label_set_text(guider_ui.main_screen_label_bat_percet_val, buf); //更新数值
    }
}



void battery_ui_update(void)
{
    float bat_percent = 0.0f;
    uint32_t bat_val;
    char buf[16];
    //读取电量
    bat_percent = get_soc();
    bat_val = (uint32_t)bat_percent; 
    lv_bar_set_value(guider_ui.main_screen_bar_battery, bat_val, LV_ANIM_OFF); //更新进度
    snprintf(buf,sizeof(buf),"%d",bat_val);
    lv_label_set_text(guider_ui.main_screen_label_bat_percet_val, buf); //更新数值
}

#endif /*__RTTHREAD__*/
