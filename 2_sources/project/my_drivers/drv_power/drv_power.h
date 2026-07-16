#ifndef __DRV_POWER__H
#define __DRV_POWER__H

#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>

#define POWER_CHARGE_PIN    GET_PIN(B, 2)   //0有效
#define POWER_STDBY_PIN     GET_PIN(B, 10)	//0有效
#define POWER_STATUS_PIN    GET_PIN(C, 1)   //1:5v供电,0:表示电池供电


typedef enum _bat_state
{
	BAT_CHARGING = 1,
	BAT_CHARGE_COMPLETE,
	BAT_CHARGE_WARNING,
	BAT_CHARGE_UNKNOW,
	BAT_STATE_END,
}BAT_STATE;

typedef enum _power_supply
{
	POWER_5V_SUPPLY = 1,
	POWER_BAT_SUPPLY,
	POWER_END,
}POWER_SUPPLY;
	

void drv_power_init(void);
BAT_STATE get_bat_charge_state(void);
POWER_SUPPLY get_power_supply_state(void);

#endif

