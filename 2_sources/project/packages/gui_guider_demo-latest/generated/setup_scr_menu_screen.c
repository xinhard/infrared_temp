/*
* Copyright 2026 NXP
* NXP Confidential and Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#include "lvgl.h"
#include <stdio.h>
#include "gui_guider.h"
#include "events_init.h"
#include "widgets_init.h"
#include "custom.h"

#include <rtthread.h>
#include <stdio.h>
#include "drv_lcd.h"
#include "drv_buzzer.h"
// #include "mlx90614.h"
#include "easyflash.h"
#include "setup_scr_menu_screen.h"
#include "setup_scr_main_screen.h"


#if 0
void setup_scr_menu_screen(lv_ui *ui)
{
	//Write codes menu_screen
	ui->menu_screen = lv_obj_create(NULL);
	lv_obj_set_size(ui->menu_screen, 240, 240);
	lv_obj_set_scrollbar_mode(ui->menu_screen, LV_SCROLLBAR_MODE_OFF);

	//Write style for menu_screen, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->menu_screen, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_cont_1
	ui->menu_screen_cont_1 = lv_obj_create(ui->menu_screen);
	lv_obj_set_pos(ui->menu_screen_cont_1, 0, 0);
	lv_obj_set_size(ui->menu_screen_cont_1, 240, 240);
	lv_obj_set_scrollbar_mode(ui->menu_screen_cont_1, LV_SCROLLBAR_MODE_ON);

	//Write style for menu_screen_cont_1, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->menu_screen_cont_1, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->menu_screen_cont_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->menu_screen_cont_1, lv_color_hex(0x2195f6), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->menu_screen_cont_1, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->menu_screen_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->menu_screen_cont_1, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->menu_screen_cont_1, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->menu_screen_cont_1, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->menu_screen_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->menu_screen_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->menu_screen_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->menu_screen_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->menu_screen_cont_1, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes menu_screen_list_1
	ui->menu_screen_list_1 = lv_list_create(ui->menu_screen_cont_1);
	ui->menu_screen_list_1_item0 = lv_list_add_btn(ui->menu_screen_list_1, LV_SYMBOL_BACKSPACE, "Back");
	ui->menu_screen_list_1_item1 = lv_list_add_btn(ui->menu_screen_list_1, LV_SYMBOL_SAVE, "save_1");
	ui->menu_screen_list_1_item2 = lv_list_add_btn(ui->menu_screen_list_1, LV_SYMBOL_SAVE, "save_2");
	lv_obj_set_pos(ui->menu_screen_list_1, 11, 25);
	lv_obj_set_size(ui->menu_screen_list_1, 82, 107);
	lv_obj_set_scrollbar_mode(ui->menu_screen_list_1, LV_SCROLLBAR_MODE_OFF);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_list_1_main_main_default
	static lv_style_t style_menu_screen_list_1_main_main_default;
	ui_init_style(&style_menu_screen_list_1_main_main_default);
	
	lv_style_set_pad_top(&style_menu_screen_list_1_main_main_default, 5);
	lv_style_set_pad_left(&style_menu_screen_list_1_main_main_default, 5);
	lv_style_set_pad_right(&style_menu_screen_list_1_main_main_default, 5);
	lv_style_set_pad_bottom(&style_menu_screen_list_1_main_main_default, 5);
	lv_style_set_bg_opa(&style_menu_screen_list_1_main_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_list_1_main_main_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_menu_screen_list_1_main_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_border_width(&style_menu_screen_list_1_main_main_default, 1);
	lv_style_set_border_opa(&style_menu_screen_list_1_main_main_default, 255);
	lv_style_set_border_color(&style_menu_screen_list_1_main_main_default, lv_color_hex(0xe1e6ee));
	lv_style_set_border_side(&style_menu_screen_list_1_main_main_default, LV_BORDER_SIDE_FULL);
	lv_style_set_radius(&style_menu_screen_list_1_main_main_default, 3);
	lv_style_set_shadow_width(&style_menu_screen_list_1_main_main_default, 0);
	lv_obj_add_style(ui->menu_screen_list_1, &style_menu_screen_list_1_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_list_1_main_scrollbar_default
	static lv_style_t style_menu_screen_list_1_main_scrollbar_default;
	ui_init_style(&style_menu_screen_list_1_main_scrollbar_default);
	
	lv_style_set_radius(&style_menu_screen_list_1_main_scrollbar_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_list_1_main_scrollbar_default, 255);
	lv_style_set_bg_color(&style_menu_screen_list_1_main_scrollbar_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_menu_screen_list_1_main_scrollbar_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(ui->menu_screen_list_1, &style_menu_screen_list_1_main_scrollbar_default, LV_PART_SCROLLBAR|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_list_1_extra_btns_main_default
	static lv_style_t style_menu_screen_list_1_extra_btns_main_default;
	ui_init_style(&style_menu_screen_list_1_extra_btns_main_default);
	
	lv_style_set_pad_top(&style_menu_screen_list_1_extra_btns_main_default, 5);
	lv_style_set_pad_left(&style_menu_screen_list_1_extra_btns_main_default, 5);
	lv_style_set_pad_right(&style_menu_screen_list_1_extra_btns_main_default, 5);
	lv_style_set_pad_bottom(&style_menu_screen_list_1_extra_btns_main_default, 5);
	lv_style_set_border_width(&style_menu_screen_list_1_extra_btns_main_default, 0);
	lv_style_set_text_color(&style_menu_screen_list_1_extra_btns_main_default, lv_color_hex(0x0D3055));
	lv_style_set_text_font(&style_menu_screen_list_1_extra_btns_main_default, &lv_font_montserratMedium_12);
	lv_style_set_text_opa(&style_menu_screen_list_1_extra_btns_main_default, 255);
	lv_style_set_radius(&style_menu_screen_list_1_extra_btns_main_default, 3);
	lv_style_set_bg_opa(&style_menu_screen_list_1_extra_btns_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_list_1_extra_btns_main_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_menu_screen_list_1_extra_btns_main_default, LV_GRAD_DIR_NONE);
	lv_obj_add_style(ui->menu_screen_list_1_item2, &style_menu_screen_list_1_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_add_style(ui->menu_screen_list_1_item1, &style_menu_screen_list_1_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_add_style(ui->menu_screen_list_1_item0, &style_menu_screen_list_1_extra_btns_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for &style_menu_screen_list_1_extra_texts_main_default
	static lv_style_t style_menu_screen_list_1_extra_texts_main_default;
	ui_init_style(&style_menu_screen_list_1_extra_texts_main_default);
	
	lv_style_set_pad_top(&style_menu_screen_list_1_extra_texts_main_default, 5);
	lv_style_set_pad_left(&style_menu_screen_list_1_extra_texts_main_default, 5);
	lv_style_set_pad_right(&style_menu_screen_list_1_extra_texts_main_default, 5);
	lv_style_set_pad_bottom(&style_menu_screen_list_1_extra_texts_main_default, 5);
	lv_style_set_border_width(&style_menu_screen_list_1_extra_texts_main_default, 0);
	lv_style_set_text_color(&style_menu_screen_list_1_extra_texts_main_default, lv_color_hex(0x0D3055));
	lv_style_set_text_font(&style_menu_screen_list_1_extra_texts_main_default, &lv_font_montserratMedium_12);
	lv_style_set_text_opa(&style_menu_screen_list_1_extra_texts_main_default, 255);
	lv_style_set_radius(&style_menu_screen_list_1_extra_texts_main_default, 3);
	lv_style_set_transform_width(&style_menu_screen_list_1_extra_texts_main_default, 0);
	lv_style_set_bg_opa(&style_menu_screen_list_1_extra_texts_main_default, 255);
	lv_style_set_bg_color(&style_menu_screen_list_1_extra_texts_main_default, lv_color_hex(0xffffff));
	lv_style_set_bg_grad_dir(&style_menu_screen_list_1_extra_texts_main_default, LV_GRAD_DIR_NONE);

	//The custom code of menu_screen.
	

	//Update current screen layout.
	lv_obj_update_layout(ui->menu_screen);

}
#endif



uint8_t screen_page_flag = 0;    // 0=main screen, 1=menu screen


/* 外部变量声明 ----------------------------------------------------------------------------*/
extern lv_ui guider_ui;
extern lv_group_t *g_key_group;

/* 私有函数声明 ----------------------------------------------------------------------------*/
static void action_reset(void);

/* 私有变量定义 -----------------------------------------------------------------------------*/
/* 菜单结构*/
typedef struct {
    const char *name;                // 菜单名称
    menu_item_type_t type;           // 菜单类型
    int *value;                      //     
    int min_val;                     //
    int max_val;                     //
    int step;                        //
    void (*action)(void);            //
    const char *fmt;                 //
    lv_obj_t *name_label;            //
    lv_obj_t *value_label;           //
} menu_item_t;

#define my_font_chinese_12  lv_font_SourceHanSerifSC_Regular_12
LV_FONT_DECLARE(my_font_chinese_12);  //使用自定义中文字体


/* -------- 1. 全局变量 -------- */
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



static menu_item_t menu_items[] = {
    {"\xE8\xBF\x94\xE5\x9B\x9E",           MENU_ITEM_NORMAL,  NULL, 0, 0, 0, NULL, NULL},                          // 返回
    {"\xE5\x8F\x91\xE5\xB0\x84\xE7\x8E\x87", MENU_ITEM_ADJUST, &g_emissivity, 10, 100, 1, NULL, "%d.%02d"},        // 发射率
    {"\xE8\x83\x8C\xE5\x85\x89",           MENU_ITEM_ADJUST, &g_backlight, 1, 10, 1, NULL, "%d"},                  // 背光
    {"\xE6\xB8\xA9\xE5\xBA\xA6\xE5\x8D\x95\xE4\xBD\x8D", MENU_ITEM_ADJUST, &g_temp_unit, 0, 1, 1, NULL, "%s"},     // 温度单位
    {"\xE9\xAB\x98\xE6\xB8\xA9\xE6\x8A\xA5\xE8\xAD\xA6", MENU_ITEM_ADJUST, &g_high_alarm, 38, 45, 1, NULL, "%dC"}, // 高温报警
    {"\xE4\xBD\x8E\xE6\xB8\xA9\xE6\x8A\xA5\xE8\xAD\xA6", MENU_ITEM_ADJUST, &g_low_alarm, 30, 37, 1, NULL, "%dC"},  // 低温报警
    {"\xE9\x9F\xB3\xE9\x87\x8F",           MENU_ITEM_ADJUST, &g_volume, 0, 4, 1, NULL, "%d"}, // 音量
    {"\xE5\xBC\x80\xE6\x9C\xBA\xE6\xAC\xA1\xE6\x95\xB0", MENU_ITEM_NORMAL, &g_boot_count, 0, 0, 0, NULL, "%d"},    // 开机次数
    {"\xE6\xB5\x8B\xE6\xB8\xA9\xE6\xAC\xA1\xE6\x95\xB0", MENU_ITEM_NORMAL, &g_measure_count, 0, 0, 0, NULL, "%d"}, // 测温次数
    {"\xE6\x81\xA2\xE5\xA4\x8D\xE5\x87\xBA\xE5\x8E\x82\xE8\xAE\xBE\xE7\xBD\xAE", MENU_ITEM_ACTION, NULL, 0, 0, 0, action_reset, NULL}, // 恢复出厂设置
    // {"\xE7\x89\x88\xE6\x9C\xAC\xE4\xBF\xA1\xE6\x81\xAF", MENU_ITEM_NORMAL, 0, 0, 0, 0, action_version, "%s"}, // 版本信息
};

#define MENU_ITEM_COUNT  (sizeof(menu_items) / sizeof(menu_items[0]))

/* -------- 4.菜单状态变量 -------- */
static lv_obj_t *menu_list = NULL;
static lv_group_t *menu_group = NULL;
static int current_edit_idx = -1;     // -1 表示当前不处于编辑状态
static int edit_backup_value = 0;     // 保存进入编辑前的数值

/* -------- 恢复出厂设置 -------- */
static void action_reset(void) {
    g_emissivity = 95;
    g_backlight  = 9;
    g_temp_unit  = 0;
    g_high_alarm = 38;
    g_low_alarm  = 35;
    g_volume     = 1;
    g_obj_temp   = 0.0f;
    ef_env_set_default();  //恢复默认参数
    printf("Factory reset done!\n");
}

static void action_version(void) {
    rt_kprintf(" Version: %s\n", g_version_str);

}

/* -------- 5. 根据菜单类型格式化显示值 -------- */
static void format_value(menu_item_t *item, char *buf, int buf_size) {
    if (item->value == NULL) {
        buf[0] = '\0';
        return;
    }
    // 温度单位需要单独处理
    if (item->type == MENU_ITEM_ADJUST && strcmp(item->name, "\xE6\xB8\xA9\xE5\xBA\xA6\xE5\x8D\x95\xE4\xBD\x8D") == 0) {
        snprintf(buf, buf_size, "%s", (*item->value == 0) ? "C" : "F");
        return;
    }
    // 发射率需要显示成小数（内部保存为整数）
    if (strcmp(item->name, "\xE5\x8F\x91\xE5\xB0\x84\xE7\x8E\x87") == 0) {
        snprintf(buf, buf_size, "%d.%02d", *item->value / 100, *item->value % 100);
        return;
    }
    //版本信息需要单独处理
    if(strcmp(item->name,"\xE7\x89\x88\xE6\x9C\xAC\xE4\xBF\xA1\xE6\x81\xAF") == 0){
        snprintf(buf, buf_size, "%s", g_version_str);
        return;
    }

    // 默认整数格式
    snprintf(buf, buf_size, "%d", *item->value);
}

/* -------- 6. 更新整个菜单界面的显示内容 -------- */
static void update_menu_display(void) {
    char buf[32];
    char name_buf[64];

    for (int i = 0; i < MENU_ITEM_COUNT; i++) {
        menu_item_t *item = &menu_items[i];
        
        // -------- 更新名称标签（编辑时增加 ">" 提示） --------
        lv_obj_t *name_label = item->name_label;
        if (name_label) {
            if (i == current_edit_idx) {
                memset(name_buf, 0, sizeof(name_buf));
                snprintf(name_buf, sizeof(name_buf), "> %s", item->name);
                lv_label_set_text(name_label, name_buf);
            } else {
                lv_label_set_text(name_label, item->name);
            }
        }
        // -------- 更新数值标签 --------
        lv_obj_t *value_label = item->value_label;
        if (!value_label) 
            continue;

        if (item->type == MENU_ITEM_NORMAL || item->type == MENU_ITEM_ADJUST) {
            if (item->value != NULL) {
                format_value(item, buf, sizeof(buf));
                lv_label_set_text(value_label, buf);
            } else {
                lv_label_set_text(value_label, "");
            }
        } else {
            lv_label_set_text(value_label, "");
        }
    }
}

/* -------- 7. 菜单按键事件处理 -------- */


/* -------- 8. 菜单按键接口（供外部调用） -------- */

void menu_key_handler(uint8_t key) {
    uint32_t current_item_value;
    EfErrCode err_code;

    if (menu_list == NULL || menu_group == NULL) {
        printf("menu_list or menu_group is NULL.\n");
        return;
    }

    lv_obj_t *focused = lv_group_get_focused(menu_group);
    if (focused == NULL) 
        return;
    int idx = (int)(intptr_t)lv_obj_get_user_data(focused);
    menu_item_t *item = &menu_items[idx];

    // ===== 编辑状态 =====
    if (current_edit_idx != -1) {
        if (key == 0) {  // 上键，增加数值
            *item->value += item->step;
            if (*item->value > item->max_val) 
                *item->value = item->max_val;
            update_menu_display();
        } else if (key == 1) {  // 下键，减少数值
            *item->value -= item->step;
            if (*item->value < item->min_val) 
                *item->value = item->min_val;
            update_menu_display();
        } else if (key == 2) {  // 确认键，退出编辑
            // 恢复按钮颜色
            lv_obj_t *edit_btn = lv_obj_get_child(menu_list, current_edit_idx);
            if (edit_btn) {
                lv_obj_set_style_bg_color(edit_btn, lv_color_hex(0x222222), LV_STATE_DEFAULT);
                lv_obj_set_style_bg_color(edit_btn, lv_color_hex(0x444444), LV_STATE_FOCUSED);
            }
            current_edit_idx = -1;
            //保存对应的参数到nor flash中。
            if(strcmp(item->name,"\xE5\x8F\x91\xE5\xB0\x84\xE7\x8E\x87") == 0)  //发射率
            {
                current_item_value = *item->value;
                err_code =  ef_set_env_blob("emit_val", &current_item_value, sizeof(current_item_value));
                if(err_code != EF_NO_ERR)
                {
                    rt_kprintf("ef_set_env_blob  emit_val ERROR.\n");
                }
            }
            else if(strcmp(item->name,"\xE6\xB8\xA9\xE5\xBA\xA6\xE5\x8D\x95\xE4\xBD\x8D") == 0) //温度单位
            {
                current_item_value = *item->value;
                err_code =  ef_set_env_blob("is_fah", &current_item_value, sizeof(current_item_value));
                if(err_code != EF_NO_ERR)
                {
                    rt_kprintf("ef_set_env_blob  is_fah ERROR.\n");
                }
            }
            else if(strcmp(item->name,"\xE9\xAB\x98\xE6\xB8\xA9\xE6\x8A\xA5\xE8\xAD\xA6") == 0) //高温报警
            {
                current_item_value = *item->value;
                err_code =  ef_set_env_blob("high_war_val", &current_item_value, sizeof(current_item_value));
                if(err_code != EF_NO_ERR)
                {
                    rt_kprintf("ef_set_env_blob  high_war_val ERROR.\n");
                }
            }
            else if(strcmp(item->name,"\xE4\xBD\x8E\xE6\xB8\xA9\xE6\x8A\xA5\xE8\xAD\xA6") == 0) //低温报警
            { 
                current_item_value = *item->value;
                err_code =  ef_set_env_blob("low_war_val", &current_item_value, sizeof(current_item_value));
                if(err_code != EF_NO_ERR)
                {
                    rt_kprintf("ef_set_env_blob  low_war_val ERROR.\n");
                }
            }
            else if(strcmp(item->name,"\xE9\x9F\xB3\xE9\x87\x8F") == 0) //音量
            {
                current_item_value = *item->value;
                err_code =  ef_set_env_blob("volume_val", &current_item_value, sizeof(current_item_value));
                if(err_code != EF_NO_ERR)
                {
                    rt_kprintf("ef_set_env_blob  volume_val ERROR.\n");
                }
            }            
            update_menu_display();
            rt_kprintf("Edit mode exited\n");
        }
        //判断是否修改了数值
        if(key == 0 || key == 1)
        {
            //如果修改了数值，操作对应的硬件，保存对应的参数
            rt_kprintf("Item %s changed to %d\n", item->name, *item->value);
            // 在这里添加对应硬件操作

            if(strcmp(item->name,"\xE8\x83\x8C\xE5\x85\x89") == 0) //背光
            {
                set_pwm_percent_param(*item->value);
            }
            else if(strcmp(item->name,"\xE6\xB8\xA9\xE5\xBA\xA6\xE5\x8D\x95\xE4\xBD\x8D") == 0) //温度单位
            {

            }
            else if(strcmp(item->name,"\xE9\xAB\x98\xE6\xB8\xA9\xE6\x8A\xA5\xE8\xAD\xA6") == 0) //高温报警
            {

            }
            else if(strcmp(item->name,"\xE4\xBD\x8E\xE6\xB8\xA9\xE6\x8A\xA5\xE8\xAD\xA6") == 0) //低温报警
            {

            }
            else if(strcmp(item->name,"\xE9\x9F\xB3\xE9\x87\x8F") == 0) //音量
            {
                buzzer_set_volume(*item->value);
            }

            // 保存参数的代码

        }
        
        return; // 编辑状态不处理其他按键
    }

    // ===== 浏览状态 =====
    if (key == 0) {         // 上键
        lv_group_focus_prev(menu_group);
        
    } else if (key == 1) {  // 下键
        lv_group_focus_next(menu_group);
        
    } else if (key == 2) {  //确认键
        // 根据菜单类型处理
        if (item->type == MENU_ITEM_NORMAL) {
            if (strcmp(item->name, "\xE8\xBF\x94\xE5\x9B\x9E") == 0) {  //返回
                // lv_obj_del(menu_list);
                // menu_list = NULL;
                printf("Menu closed. Switching to main screen...\n");
                switch_to_main_screen();
                //更新主页面：测温，温度单位，测温次数，发射率
                main_screen_update();
                screen_page_flag = 0; //切换到主屏幕
            }
        } else if (item->type == MENU_ITEM_ADJUST) {
            // 进入编辑模式
            current_edit_idx = idx;
            // 设置编辑状态下的颜色
            lv_obj_set_style_bg_color(focused, lv_color_hex(0xbf00ff), LV_STATE_DEFAULT);
            lv_obj_set_style_bg_color(focused, lv_color_hex(0xFF0000), LV_STATE_FOCUSED);
            update_menu_display();
            printf("Entering edit mode for %s\n", item->name);
        } else if (item->type == MENU_ITEM_ACTION) {
            if (item->action) {
                item->action();
                if (strcmp(item->name, "\xE6\x81\xA2\xE5\xA4\x8D\xE5\x87\xBA\xE5\x8E\x82\xE8\xAE\xBE\xE7\xBD\xAE") == 0) {
                    update_menu_display();
                }
            }
        }
      
    }
}


/* 原来的 menu_create 函数，改为返回屏幕对象 */
lv_obj_t* menu_screen_create(void)
{
    // 1. 创建独立屏幕（父对象为 NULL）
    lv_obj_t *menu_scr = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(menu_scr, lv_color_hex(0x111111), 0); // 深色背景

    // 2. 在菜单屏幕上创建列表（之前用 lv_scr_act()，现在改为 menu_scr）
    menu_list = lv_list_create(menu_scr);
    lv_obj_set_size(menu_list, LV_PCT(100), LV_PCT(100));
    lv_obj_align(menu_list, LV_ALIGN_CENTER, 0, 0);

    // 3. 创建菜单项（按钮）—— 与原来完全相同，只是父对象为 menu_scr 或其子控件
    for (int i = 0; i < MENU_ITEM_COUNT; i++) {
        lv_obj_t *btn = lv_list_add_btn(menu_list, NULL, "");
        lv_obj_set_user_data(btn, (void *)(intptr_t)i);
        lv_obj_set_style_bg_color(btn, lv_color_hex(0x222222), LV_STATE_DEFAULT);
        lv_obj_set_style_bg_color(btn, lv_color_hex(0x444444), LV_STATE_FOCUSED);

        lv_obj_set_style_bg_opa(btn,LV_OPA_COVER,LV_STATE_FOCUSED); // 确保焦点时背景不透明

        // 删除默认标签
        lv_obj_t *old_label = lv_obj_get_child(btn, 0);
        if (old_label) lv_obj_del(old_label);

        // 创建水平 flex 容器
        lv_obj_t *row = lv_obj_create(btn);
        lv_obj_set_size(row, LV_PCT(100), LV_SIZE_CONTENT);
        lv_obj_set_style_border_width(row, 0, 0);
        lv_obj_set_style_pad_all(row, 0, 0);
        lv_obj_set_style_bg_opa(row, LV_OPA_TRANSP, 0);
        lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
        lv_obj_set_flex_align(row, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

        // 名称标签
        lv_obj_t *name_label = lv_label_create(row);
        lv_label_set_text(name_label, menu_items[i].name);
        lv_obj_set_style_text_color(name_label, lv_color_hex(0xFFFFFF), 0);
        lv_obj_set_style_text_font(name_label, &my_font_chinese_12, 0);
        menu_items[i].name_label = name_label;

        // 数值标签
        lv_obj_t *value_label = lv_label_create(row);
        lv_label_set_text(value_label, "0");
        lv_obj_set_style_text_color(value_label, lv_color_hex(0xFFFFFF), 0);
        menu_items[i].value_label = value_label;
    }

    // 更新显示
    update_menu_display();

    // menu_group = g_key_group;
    menu_group = lv_group_get_default();  // 获取默认组
    if (menu_group) {
        lv_group_remove_all_objs(menu_group);
        rt_kprintf("menu_group object count after switch: %d\n", lv_group_get_obj_count(menu_group));
    }
    // 将所有按钮加入焦点组
    for (int i = 0; i < MENU_ITEM_COUNT; i++) {
        lv_obj_t *btn = lv_obj_get_child(menu_list, i);
        if (btn) {
            lv_group_add_obj(menu_group, btn);
        }
    }

    lv_obj_t *first_btn = lv_obj_get_child(menu_list, NULL);
    if (first_btn) {
        // 默认选中第一个
        lv_group_focus_obj(first_btn);      
    }
    
    // 检查焦点组中的对象数量
    rt_kprintf("menu_group has %d objects (expected %d)\n", lv_group_get_obj_count(menu_group), MENU_ITEM_COUNT);
    // 返回菜单屏幕对象
    return menu_scr;
}


void menu_create(void)
{
    lv_obj_t *menu_scr = menu_screen_create();
    lv_scr_load(menu_scr);
}




void print_rt_memory(void) {
    rt_uint32_t total, used, max_used;
    
    // 调用函数获取内存信息
    rt_memory_info(&total, &used, &max_used);
    
    rt_kprintf("Total memory: %d bytes\n", total);
    rt_kprintf("Used memory : %d bytes\n", used);
    rt_kprintf("Max used    : %d bytes\n", max_used);
}


/* -------- 页面切换-------- */

/* 切换到主页面 */
void switch_to_main_screen(void)
{
    // 1. 先清空组中的所有对象（确保组不持有任何已删除对象的引用）
    if (menu_group) {
        lv_group_remove_all_objs(menu_group);
        rt_kprintf("Group cleared, object count: %d\n", lv_group_get_obj_count(menu_group));
    }
    // 3. 创建主屏幕
    setup_scr_main_screen(&guider_ui); //直接调用steup函数，它会根据del标志决定是否创建
    lv_scr_load_anim(guider_ui.main_screen,LV_SCR_LOAD_ANIM_NONE,0,0,true); // 切换到主屏幕，为true时，并删除当前屏幕
    // lv_scr_load(guider_ui.main_screen); // 切换到主屏幕
    // lv_scr_load_anim(guider_ui.main_screen,LV_SCR_LOAD_ANIM_NONE,0,0,false); // 切换到主屏幕，不删除当前屏幕（菜单屏幕），以便调试内存泄漏
    rt_kprintf("Main screen loaded, addr: %p\n", guider_ui.main_screen);
    print_rt_memory();

}



/* 切换到菜单页面（重新创建菜单屏幕） */
void switch_to_menu_screen(void)
{
    lv_obj_t *menu_scr = menu_screen_create();
    if (menu_scr) {

        lv_scr_load_anim(menu_scr,LV_SCR_LOAD_ANIM_NONE,0,0,true);
        // lv_scr_load(menu_scr);
        // lv_refr_now(NULL);
        rt_kprintf("Current screen: %p\n", lv_scr_act());
    } 
    print_rt_memory();

}


