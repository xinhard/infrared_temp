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
#include "setup_scr_main_screen.h"

extern int  g_emissivity;              // 发射率 (存储为整数，显示时除以100)

extern int  g_temp_unit;               // 0=C, 1=℉
extern int  g_high_alarm;              // 高温报警
extern int  g_low_alarm;               // 低温报警

extern int  g_measure_count;           // 测温次数

extern float g_obj_temp;               //目标温度

const char *strc = "\xE2\x84\x83";  //UTF-8下的℃
const char *strf = "\xE2\x84\x89";  //UTF-8下的℉
// const char *strf = "℉";  //UTF-8下的℉


extern void battery_ui_update(void);


void setup_scr_main_screen(lv_ui *ui)
{
	//Write codes main_screen
	ui->main_screen = lv_obj_create(NULL);
	lv_obj_set_size(ui->main_screen, 240, 240);
	lv_obj_set_scrollbar_mode(ui->main_screen, LV_SCROLLBAR_MODE_OFF);

	//Write style for main_screen, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->main_screen, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_cont_main
	ui->main_screen_cont_main = lv_obj_create(ui->main_screen);
	lv_obj_set_pos(ui->main_screen_cont_main, 0, 0);
	lv_obj_set_size(ui->main_screen_cont_main, 240, 240);
	lv_obj_set_scrollbar_mode(ui->main_screen_cont_main, LV_SCROLLBAR_MODE_OFF);

	//Write style for main_screen_cont_main, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_cont_main, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_opa(ui->main_screen_cont_main, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_color(ui->main_screen_cont_main, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_border_side(ui->main_screen_cont_main, LV_BORDER_SIDE_FULL, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_cont_main, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_cont_main, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->main_screen_cont_main, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->main_screen_cont_main, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_cont_main, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_cont_main, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_cont_main, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_cont_main, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_cont_main, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    char buf[16];
    snprintf(buf,sizeof(buf),"%.2f",g_obj_temp);
	//Write codes main_screen_label_temp
	ui->main_screen_label_temp = lv_label_create(ui->main_screen_cont_main);
	lv_label_set_text(ui->main_screen_label_temp, buf);
	lv_label_set_long_mode(ui->main_screen_label_temp, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_temp, 43, 92);
	lv_obj_set_size(ui->main_screen_label_temp, 129, 55);

	//Write style for main_screen_label_temp, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_temp, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_temp, &lv_font_SourceHanSerifSC_Regular_46, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_temp, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_temp, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_temp, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_temp, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_2
	ui->main_screen_label_2 = lv_label_create(ui->main_screen_cont_main);
//	char *strc = "℃";
//	char *strc = "\xB0\x43";
	// char *strc = "\xE2\x84\x83";  //UTF-8下的℃
	lv_label_set_text(ui->main_screen_label_2,strc);
	lv_label_set_long_mode(ui->main_screen_label_2, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_2, 188, 116);
	lv_obj_set_size(ui->main_screen_label_2, 28, 22);

	//Write style for main_screen_label_2, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_2, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_2, &lv_font_SourceHanSerifSC_Regular_20, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_2, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_2, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_2, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_2, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

    //设置测温2个标签为NULL，防止删除时候野指针。
    // ui->main_screen_label_3 = NULL;
    // ui->main_screen_label_temp_num = NULL;
#if 1
	//Write codes main_screen_label_3
	ui->main_screen_label_3 = lv_label_create(ui->main_screen_cont_main);
	lv_label_set_text(ui->main_screen_label_3, "测温编号:");
	lv_label_set_long_mode(ui->main_screen_label_3, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_3, 8, 214);
	lv_obj_set_size(ui->main_screen_label_3, 74, 14);

	//Write style for main_screen_label_3, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_3, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_3, &lv_font_SourceHanSerifSC_Regular_12, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_3, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_3, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_3, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_3, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_temp_num
	ui->main_screen_label_temp_num = lv_label_create(ui->main_screen_cont_main);
	lv_label_set_text(ui->main_screen_label_temp_num, "0");
	lv_label_set_long_mode(ui->main_screen_label_temp_num, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_temp_num, 80, 214);
	lv_obj_set_size(ui->main_screen_label_temp_num, 49, 14);

	//Write style for main_screen_label_temp_num, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_temp_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_temp_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_temp_num, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_temp_num, &lv_font_SourceHanSerifSC_Regular_12, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_temp_num, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_temp_num, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_temp_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_temp_num, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_temp_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_temp_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_temp_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_temp_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_temp_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_temp_num, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
#endif




	//Write codes main_screen_label_5
	ui->main_screen_label_5 = lv_label_create(ui->main_screen_cont_main);
	lv_label_set_text(ui->main_screen_label_5, "ε=");
	lv_label_set_long_mode(ui->main_screen_label_5, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_5, 4, 11);
	lv_obj_set_size(ui->main_screen_label_5, 28, 16);

	//Write style for main_screen_label_5, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_5, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_5, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_5, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_5, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_5, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_5, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_emit_val
	ui->main_screen_label_emit_val = lv_label_create(ui->main_screen_cont_main);
	lv_label_set_text(ui->main_screen_label_emit_val, "0.95");
	lv_label_set_long_mode(ui->main_screen_label_emit_val, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_emit_val, 27, 11);
	lv_obj_set_size(ui->main_screen_label_emit_val, 38, 16);

	//Write style for main_screen_label_emit_val, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_emit_val, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_emit_val, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_emit_val, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_emit_val, &lv_font_SourceHanSerifSC_Regular_14, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_emit_val, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_emit_val, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_emit_val, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_emit_val, LV_TEXT_ALIGN_RIGHT, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_emit_val, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_emit_val, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_emit_val, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_emit_val, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_emit_val, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_emit_val, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_bar_battery
	ui->main_screen_bar_battery = lv_bar_create(ui->main_screen_cont_main);
	// lv_obj_set_style_anim_time(ui->main_screen_bar_battery, 1000, 0);
	lv_bar_set_mode(ui->main_screen_bar_battery, LV_BAR_MODE_NORMAL);
	lv_bar_set_range(ui->main_screen_bar_battery, 0, 100);
	lv_bar_set_value(ui->main_screen_bar_battery, 50, LV_ANIM_OFF);
	lv_obj_set_pos(ui->main_screen_bar_battery, 159, 11);
	lv_obj_set_size(ui->main_screen_bar_battery, 36, 16);

	//Write style for main_screen_bar_battery, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->main_screen_bar_battery, 60, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->main_screen_bar_battery, lv_color_hex(0x2a2f34), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->main_screen_bar_battery, LV_GRAD_DIR_NONE, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_bar_battery, 10, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_bar_battery, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style for main_screen_bar_battery, Part: LV_PART_INDICATOR, State: LV_STATE_DEFAULT.
	lv_obj_set_style_bg_opa(ui->main_screen_bar_battery, 255, LV_PART_INDICATOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(ui->main_screen_bar_battery, lv_color_hex(0x2195f6), LV_PART_INDICATOR|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_grad_dir(ui->main_screen_bar_battery, LV_GRAD_DIR_NONE, LV_PART_INDICATOR|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_bar_battery, 10, LV_PART_INDICATOR|LV_STATE_DEFAULT);

	//Write codes main_screen_label_bat_percet_val
	ui->main_screen_label_bat_percet_val = lv_label_create(ui->main_screen_cont_main);
	lv_label_set_text(ui->main_screen_label_bat_percet_val, "50");
	lv_label_set_long_mode(ui->main_screen_label_bat_percet_val, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_bat_percet_val, 192, 11);
	lv_obj_set_size(ui->main_screen_label_bat_percet_val, 31, 14);

	//Write style for main_screen_label_bat_percet_val, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_bat_percet_val, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_bat_percet_val, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_bat_percet_val, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_bat_percet_val, &lv_font_SourceHanSerifSC_Regular_12, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_bat_percet_val, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_bat_percet_val, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_bat_percet_val, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_bat_percet_val, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_bat_percet_val, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_bat_percet_val, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_bat_percet_val, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_bat_percet_val, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_bat_percet_val, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_bat_percet_val, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write codes main_screen_label_6
	ui->main_screen_label_6 = lv_label_create(ui->main_screen_cont_main);
	lv_label_set_text(ui->main_screen_label_6, "%");
	lv_label_set_long_mode(ui->main_screen_label_6, LV_LABEL_LONG_WRAP);
	lv_obj_set_pos(ui->main_screen_label_6, 220, 11);
	lv_obj_set_size(ui->main_screen_label_6, 15, 14);

	//Write style for main_screen_label_6, Part: LV_PART_MAIN, State: LV_STATE_DEFAULT.
	lv_obj_set_style_border_width(ui->main_screen_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_radius(ui->main_screen_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_color(ui->main_screen_label_6, lv_color_hex(0x000000), LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_font(ui->main_screen_label_6, &lv_font_SourceHanSerifSC_Regular_12, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_opa(ui->main_screen_label_6, 255, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_letter_space(ui->main_screen_label_6, 2, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_line_space(ui->main_screen_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_text_align(ui->main_screen_label_6, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_bg_opa(ui->main_screen_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_top(ui->main_screen_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_right(ui->main_screen_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_bottom(ui->main_screen_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_pad_left(ui->main_screen_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);
	lv_obj_set_style_shadow_width(ui->main_screen_label_6, 0, LV_PART_MAIN|LV_STATE_DEFAULT);

	//The custom code of main_screen.

    battery_ui_update();  //更新电量进度、标签
	//Update current screen layout.
	lv_obj_update_layout(ui->main_screen);

}


static float celsius_to_fahrenheit(float celsius)
{
    return celsius * 9.0f / 5.0f + 32.0f;
}

void main_screen_update(void)
{
    char buf[16];


    if(g_temp_unit == 0) 
    {
        snprintf(buf,sizeof(buf),"%.2f",g_obj_temp);  //摄氏度
    }
    else if(g_temp_unit == 1)
    {
        snprintf(buf,sizeof(buf),"%.2f",celsius_to_fahrenheit(g_obj_temp));  //华氏度
    }
    //温度
    lv_label_set_text(guider_ui.main_screen_label_temp,buf);
    
    //温度单位
    memset(buf,0,sizeof(buf));
    snprintf(buf, sizeof(buf), "%s", (g_temp_unit == 0) ? strc: strf);
    lv_label_set_text(guider_ui.main_screen_label_2,buf);
    
    //测温编号
    memset(buf,0,sizeof(buf));
    // g_measure_count++;
    snprintf(buf,sizeof(buf),"%d",g_measure_count);
    lv_label_set_text(guider_ui.main_screen_label_temp_num, buf);

    //主页面颜色更新

    
    if(g_obj_temp > g_high_alarm)   //大于设定上限温度，背景浅红色
    {
        lv_obj_set_style_border_color(guider_ui.main_screen_cont_main, lv_color_hex(0xED3838), LV_PART_MAIN|LV_STATE_DEFAULT);
        lv_obj_set_style_bg_color(guider_ui.main_screen_cont_main, lv_color_hex(0xED3838), LV_PART_MAIN|LV_STATE_DEFAULT);
    }
    else if(g_obj_temp < g_high_alarm && g_obj_temp > g_low_alarm) //小于设定上限温度，大于设定下限温度，默认白色
    {
        lv_obj_set_style_border_color(guider_ui.main_screen_cont_main, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
        lv_obj_set_style_bg_color(guider_ui.main_screen_cont_main, lv_color_hex(0xffffff), LV_PART_MAIN|LV_STATE_DEFAULT);
    }
    else if(g_obj_temp < g_low_alarm) //小于设定设定下限温度，背景浅绿色
    {
        lv_obj_set_style_border_color(guider_ui.main_screen_cont_main, lv_color_hex(0x91F621), LV_PART_MAIN|LV_STATE_DEFAULT);
        lv_obj_set_style_bg_color(guider_ui.main_screen_cont_main, lv_color_hex(0x91F621), LV_PART_MAIN|LV_STATE_DEFAULT);
    }
    

    //电池电量,不在这里更新

    //发射率
    memset(buf,0,sizeof(buf));
    snprintf(buf, sizeof(buf), "%d.%02d", g_emissivity / 100, g_emissivity % 100);
    lv_label_set_text(guider_ui.main_screen_label_emit_val, buf);


}

