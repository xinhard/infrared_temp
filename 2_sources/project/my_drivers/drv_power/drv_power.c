#include "drv_power.h"

void drv_power_init(void)
{
	rt_pin_mode(POWER_CHARGE_PIN,PIN_MODE_INPUT);
	rt_pin_mode(POWER_STDBY_PIN,PIN_MODE_INPUT);
	rt_pin_mode(POWER_STATUS_PIN,PIN_MODE_INPUT);
}


BAT_STATE get_bat_charge_state(void)
{
	BAT_STATE state;
	rt_ssize_t charge_pin_state;
	rt_ssize_t stdby_pin_state;
	charge_pin_state = rt_pin_read(POWER_CHARGE_PIN);
	stdby_pin_state  = rt_pin_read(POWER_STDBY_PIN);
	if(charge_pin_state == 0 && stdby_pin_state == 1)
	{
		state = BAT_CHARGING;
	}
	else if(charge_pin_state == 1 && stdby_pin_state  == 0)
	{
		state = BAT_CHARGE_COMPLETE;
	}
	else if(charge_pin_state == 1 && stdby_pin_state  == 1)
	{
		state = BAT_CHARGE_WARNING;
	}
	else 
	{
		state = BAT_CHARGE_UNKNOW;
	}
	// rt_kprintf("charge state: %d\n",(int)state);
	return state;
}
MSH_CMD_EXPORT(get_bat_charge_state,get bat charge state);

POWER_SUPPLY get_power_supply_state(void)
{
	POWER_SUPPLY state;
	rt_ssize_t pin_state = rt_pin_read(POWER_STATUS_PIN);
	if(pin_state)
		state = POWER_5V_SUPPLY;
	else 
		state = POWER_BAT_SUPPLY;
//	rt_kprintf("power supply state:%d\n",(int)state);
	return state;
}

MSH_CMD_EXPORT(get_power_supply_state,get power supply state);

