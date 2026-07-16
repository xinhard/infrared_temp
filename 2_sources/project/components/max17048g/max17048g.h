#ifndef __MAX17048G__H
#define __MAX17048G__H

#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>


#define MAX17048G_ADDR 		0x36

// MAX17048�Ĵ�����ַ
#define REG_VCELL     		0x02
#define REG_SOC       		0x04
#define REG_MODE      		0x06
#define REG_VERSION   		0x08
#define REG_HIBRT     		0x0A
#define REG_CONFIG    		0x0C
#define REG_VALRT     		0x14
#define REG_CRATE     		0x16
#define REG_VRESET_ID 		0x18
#define REG_STATUS    		0x1A
#define REG_COMMAND   		0xFE

// �澯��־
#define ALERT_VOLTAGE_HIGH  0x40
#define ALERT_VOLTAGE_LOW   0x20
#define ALERT_VOLTAGE_RST   0x10
#define ALERT_SOC_LOW       0x08
#define ALERT_SOC_CHANGE    0x04

// �澯��ֵ����
#define SOC_ALERT_THRESHOLD 20   // SOC���ڴ�ֵʱ�澯 (%)
#define VOLT_ALERT_MIN      3.3       // ��ѹ���ڴ�ֵʱ�澯 (V)


int max17048g_init(void);

float get_soc(void);
char* get_charge_state(void);


#endif


