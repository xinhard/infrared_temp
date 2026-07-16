#include "mlx90614.h"
#include <stdio.h>
#define MLX90614_I2C_BUS_NAME    "i2c0"



static struct rt_i2c_bus_device *i2c_bus = RT_NULL;	//I2C�����豸���

static int iic_read_regs(struct rt_i2c_bus_device *bus, uint8_t device_addr, uint8_t reg_addr, uint8_t *data, int len);
static uint8_t pec_calculation(uint8_t *dat , uint8_t len);
static float get_emissivity(void);


void init_mlx90614(void)
{
	rt_kprintf("init_mlx90614\n");
	i2c_bus = (struct rt_i2c_bus_device *)rt_device_find(MLX90614_I2C_BUS_NAME);
	if(i2c_bus == RT_NULL)
	{
		rt_kprintf("can't find %s device!\n",MLX90614_I2C_BUS_NAME);
		return ;
	}
	rt_kprintf("find %s device!\n",MLX90614_I2C_BUS_NAME);
	//��ȡ�豸ID
	
	
}


static int iic_read_regs(struct rt_i2c_bus_device *bus, uint8_t device_addr, uint8_t reg_addr, uint8_t *data, int len)
{
	int res = RT_EOK;
	int ret;
	
	struct rt_i2c_msg msgs[2];
	//��Ϣ0��д�Ĵ�����ַ����ֹͣ�źţ��Ա����תΪ����
	msgs[0].addr  = device_addr;
	msgs[0].flags = RT_I2C_WR | RT_I2C_NO_STOP;
	msgs[0].buf   = &reg_addr;
	msgs[0].len   = 1;
	//��Ϣ1����
	msgs[1].addr  = device_addr;
	msgs[1].flags = RT_I2C_RD;
	msgs[1].buf   = data;
	msgs[1].len   = len;
	ret = rt_i2c_transfer(bus,msgs,2); //�˴�2Ϊmsg������
	if(ret != 2)
	{
		res = -1;
		rt_kprintf("iic_read_regs failed, ret = %d\n", ret);
        return res;
	}
	return res;
}

float get_temp(void)
{
	float temp = 0.0f;
	uint16_t temp_raw;
	int res = 0;
	uint8_t buff[3];
	res = iic_read_regs(i2c_bus,MLX90614_ADDR,RAM_TOBJ1,buff,3);
	if(res != RT_EOK)
	{
		rt_kprintf("mlx90614_get_temp failed, res = %d\n", res);
		return 0.0f;
	}
	// ��ӡ��ȡ����ԭʼ����
    rt_kprintf("read buff [0]:0x%02x [1]:0x%02x [2]:0x%02x\n", buff[0], buff[1], buff[2]);

    // ... ������ PEC У����¶ȼ��㱣�ֲ��� ...
    unsigned char arr[6] = {0};
    arr[0] = (MLX90614_ADDR << 1);
    arr[1] = RAM_TOBJ1;
    arr[2] = (MLX90614_ADDR << 1) + 1;
    arr[3] = buff[0];
    arr[4] = buff[1];

    if (pec_calculation(arr, 5) == buff[2]) 
	{
        temp_raw = (uint16_t)((buff[1] << 8) | buff[0]);
        temp = (temp_raw * 0.02f) - 273.15f;
		char str_buf[10];
		rt_memset(str_buf,0,sizeof(str_buf));
		sprintf(str_buf,"%.2f",temp);
		rt_kprintf("%s\n",str_buf);			
    } 
	else 
	{
        rt_kprintf("PEC_Calculation ERROR.\n");
    }
	
	return temp;
}
MSH_CMD_EXPORT(get_temp,get_temp);


#if 0
float mlx90614_read_temp(uint8_t reg_addr)
{
    unsigned char buff[3] = {0};
    uint8_t write_buf[1] = {reg_addr};
    struct rt_i2c_msg msgs[2];       // ������Ϣ��һ��д��һ����
    int ret;
    uint16_t temp = 0;
    float T = 0.0f;

    // ��Ϣ0��д�Ĵ�����ַ����ֹͣ�źţ��Ա����תΪ����
    msgs[0].addr  = MLX90614_ADDR;
    msgs[0].flags = RT_I2C_WR | RT_I2C_NO_STOP;  // �ؼ���������ֹͣ�ź�
    msgs[0].buf   = write_buf;
    msgs[0].len   = 1;

    // ��Ϣ1����ȡ���ݣ�3�ֽڣ���8λ + ��8λ + PEC��
    msgs[1].addr  = MLX90614_ADDR;
    msgs[1].flags = RT_I2C_RD;
    msgs[1].buf   = buff;
    msgs[1].len   = 3;

    // һ���Է���������Ϣ����ܻ����м��Զ������ظ���ʼ����
    ret = rt_i2c_transfer(i2c_bus, msgs, 2);
    if (ret != 2) 
	{
        rt_kprintf("mlx90614 read failed, ret = %d\n", ret);
        return 0.0f;
    }

    // ��ӡ��ȡ����ԭʼ����
    rt_kprintf("read buff [0]:0x%02x [1]:0x%02x [2]:0x%02x\n", buff[0], buff[1], buff[2]);

    // ... ������ PEC У����¶ȼ��㱣�ֲ��� ...
    unsigned char arr[6] = {0};
    arr[0] = (MLX90614_ADDR << 1);
    arr[1] = reg_addr;
    arr[2] = (MLX90614_ADDR << 1) + 1;
    arr[3] = buff[0];
    arr[4] = buff[1];

    if (PEC_Calculation(arr, 5) == buff[2]) 
	{
        temp = (uint16_t)((buff[1] << 8) | buff[0]);
        T = (temp * 0.02f) - 273.15f;
		char str_buf[10];
		rt_memset(str_buf,0,sizeof(str_buf));
		sprintf(str_buf,"%.2f",T);
		rt_kprintf("%s\n",str_buf);			
    } 
	else 
	{
        rt_kprintf("PEC_Calculation ERROR.\n");
    }

    return T;
}
#endif


static float get_emissivity(void)
{
	float emit = 0.0f;
	
	uint16_t temp_raw;
	int res = 0;
	uint8_t buff[3];
	res = iic_read_regs(i2c_bus,MLX90614_ADDR,EMISSIVITY,buff,3);
	if(res != RT_EOK)
	{
		rt_kprintf("mlx90614_get_temp failed, res = %d\n", res);
		return 0.0f;
	}
	// ��ӡ��ȡ����ԭʼ����
    rt_kprintf("read buff [0]:0x%02x [1]:0x%02x [2]:0x%02x\n", buff[0], buff[1], buff[2]);

    unsigned char arr[6] = {0};
    arr[0] = (MLX90614_ADDR << 1);
    arr[1] = EMISSIVITY;
    arr[2] = (MLX90614_ADDR << 1) + 1;
    arr[3] = buff[0];
    arr[4] = buff[1];

    if (pec_calculation(arr, 5) == buff[2]) 
	{
        temp_raw = (uint16_t)((buff[1] << 8) | buff[0]);
		emit = temp_raw/65535.0f;
		
		char str_buf[10];
		rt_memset(str_buf,0,sizeof(str_buf));
		sprintf(str_buf,"%.2f",emit);
		rt_kprintf("emissivity: %s\n",str_buf);			
    } 
	else 
	{
        rt_kprintf("PEC_Calculation ERROR.\n");
    }	
	
	
	return emit;
}
MSH_CMD_EXPORT(get_emissivity,get_emissivity);




/******************************************************************
 * �� �� �� �ƣ�pec_calculation
 * �� �� ˵ ����PECУ��
 * �� �� �� �Σ�pecҪУ������ݵ�ַ   lenУ��ĳ���
 * �� �� �� �أ�У����ֵ
 * ��       �ߣ�LC
 * ��       ע����
******************************************************************/
static uint8_t pec_calculation(uint8_t *dat , uint8_t len)	
{
    unsigned char i;
    unsigned char crc=0;
    while( len-- )
    {
        crc ^= *dat++;
        for( i=0 ; i<8 ; i++ )
        {
            if( crc&0x80 )
            {
                crc = (crc<<1)^0x07;
            }
            else
            {
                crc = (crc<<1);
            }
        }
    }
    return crc;
}




