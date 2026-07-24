#ifndef  SETUP_SCR_MENU_SCREEN__H
#define  SETUP_SCR_MENU_SCREEN__H
#include <rtthread.h>
#include "lvgl.h"
/* 菜单选项类型 */
typedef enum {
    MENU_ITEM_NORMAL,   //普通选项
    MENU_ITEM_ADJUST,   //可调选项 
    MENU_ITEM_ACTION,   //动作选项
} menu_item_type_t;

/* 按键定义 */
#define KEY_UP     0
#define KEY_DOWN   1
#define KEY_ENTER  2

void menu_key_handler(uint8_t key);
lv_obj_t* menu_screen_create(void);
/* -------- 页面切换-------- */
/* 切换到主页面 */
void switch_to_main_screen(void);
/* 切换到菜单页面（重新创建菜单屏幕）*/
void switch_to_menu_screen(void);


#endif


