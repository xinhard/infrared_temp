#ifndef __MLX90614__H
#define __MLX90614__H
#include <rtthread.h>
#include <rtdevice.h>
#include <board.h>

#define MLX90614_ADDR   0x5A
#define SA				0x00 //…Ë±∏µÿ÷∑

#define RAM_ACCESS		0x00 //RAM access command RAM
#define EEPROM_ACCESS	0x20 //EEPROM access command EEPROM
#define RAM_TOBJ1		0x07 //To1 address in the eeprom  -70.01 ~ 382.19

#define EMISSIVITY      0x24

#define DEVICE_ID_1     0x3C
#define DEVICE_ID_2     0x3D
#define DEVICE_ID_3     0x3E
#define DEVICE_ID_4     0x3F

void init_mlx90614(void);
float get_temp(void);


#endif




