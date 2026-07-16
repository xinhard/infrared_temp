#include "max17048g.h"
#include <stdbool.h>
#include <stdio.h>

#define MAX17048G_I2C_BUS_NAME    "i2c0"
static struct rt_i2c_bus_device *i2c_bus = RT_NULL;	//I2C总线设备句柄



/* 写传感器寄存器 */
static rt_err_t write_reg(struct rt_i2c_bus_device *bus, rt_uint8_t reg, rt_uint8_t *data)
{
    rt_uint8_t buf[3];
    struct rt_i2c_msg msgs;
    rt_uint32_t buf_size = 1;
	rt_ssize_t ret;

    buf[0] = reg; 
    if (data != RT_NULL)
    {
        buf[1] = data[0];
        buf[2] = data[1];
        buf_size = 3;
    }

    msgs.addr = MAX17048G_ADDR;
    msgs.flags = RT_I2C_WR;
    msgs.buf = buf;
    msgs.len = buf_size;

    /* 调用I2C设备接口传输数据 */
	ret = rt_i2c_transfer(bus, &msgs, 1);
    if (ret == 1)
    {
        return RT_EOK;
    }
    else
    {
		rt_kprintf("write_reg res = %d\n",ret);
        return ret;
    }
}

/* 读传感器寄存器数据 */
static rt_err_t read_regs(struct rt_i2c_bus_device *bus, rt_uint8_t len, rt_uint8_t *buf)
{
    struct rt_i2c_msg msgs;

    msgs.addr = MAX17048G_ADDR;
    msgs.flags = RT_I2C_RD;
    msgs.buf = buf;
    msgs.len = len;

    /* 调用I2C设备接口传输数据 */
    if (rt_i2c_transfer(bus, &msgs, 1) == 1)
    {
        return RT_EOK;
    }
    else
    {
        return -RT_ERROR;
    }
}


uint16_t max_read(uint8_t reg_addr) 
{
	uint16_t rsp_val = 0x00;
	uint8_t temp[2];
	uint8_t write_buf[1] = { reg_addr };
	struct rt_i2c_msg msgs[2];
	int ret;
	//消息0：写寄存器地址，无停止信号，以便后续转为读
	msgs[0].addr = MAX17048G_ADDR;
	msgs[0].flags = RT_I2C_WR | RT_I2C_NO_STOP;
	msgs[0].buf = write_buf;
	msgs[0].len = 1;
	
	
	//消息1：读数据，2个字节
	msgs[1].addr  = MAX17048G_ADDR;
	msgs[1].flags = RT_I2C_RD;
	msgs[1].buf   = temp;
	msgs[1].len   = 2;
	//一次性发送2个消息，框架会在中间自动插入重复起始条件
	ret = rt_i2c_transfer(i2c_bus,msgs,2);
	if(ret != 2)
	{
		rt_kprintf("max17048g read failed ,ret = %d\n",ret);
		return 0;
	}
	rsp_val = temp[0]<<8 | temp[1];
	return rsp_val;
}



#if 0
uint16_t max_read(uint8_t reg) 
{
	uint8_t temp[2];
	rt_err_t iic_res;
	uint16_t rsp_val = 0x00;
	iic_res = write_reg(i2c_bus,reg,RT_NULL);
	if(iic_res != RT_EOK)
	{
		rt_kprintf("write_reg ERROR,iic_res = %d\n",iic_res);
		return 0x00;
	}
	iic_res = read_regs(i2c_bus,2,temp);	
	if(iic_res != RT_EOK)
	{
		rt_kprintf("read_regs ERROR,iic_res = %d\n",iic_res);
		return 0x00;
	}
//	rt_kprintf("read version [0]:0x%02x [1]:0x%02x\n",version[0],version[1]);
	rsp_val = temp[0]<<8 | temp[1];
	return rsp_val;
}
#endif


// I2C写入
bool max_write(uint8_t reg, uint16_t value) 
{
	uint8_t temp[2];
	rt_err_t iic_res;
	
	temp[0] = value>>8;
	temp[1] = value&0x00ff;
	iic_res = write_reg(i2c_bus,reg,temp);
	if(iic_res != RT_EOK)
	{
		rt_kprintf("write_reg ERROR,iic_res = %d\n",iic_res);
		return false;
	}
	return true;
}



int max17048g_init(void)
{
	int res = 0;
	uint8_t version[2];
	rt_err_t iic_res;
	
//	rt_kprintf("i2c0 SDA pin num:%d\n",GET_PIN(C, 9));	//41
//	rt_kprintf("i2c0 SCL pin num:%d\n",GET_PIN(A, 8));  //8
	
	i2c_bus = (struct rt_i2c_bus_device *)rt_device_find(MAX17048G_I2C_BUS_NAME);
	if(i2c_bus == RT_NULL)
	{
		rt_kprintf("can't find %s device!\n",MAX17048G_I2C_BUS_NAME);
		return -1;
	}
	rt_kprintf("find %s device!\n",MAX17048G_I2C_BUS_NAME);
    // 检测芯片版本号
	iic_res = write_reg(i2c_bus,REG_VERSION,RT_NULL);
	if(iic_res != RT_EOK)
	{
		rt_kprintf("write_reg ERROR,iic_res = %d\n",iic_res);
		return iic_res;
	}
	iic_res = read_regs(i2c_bus,2,version);	//获取版本号
	if(iic_res != RT_EOK)
	{
		rt_kprintf("read_regs ERROR,iic_res = %d\n",iic_res);
		return iic_res;
	}
//	rt_kprintf("read version [0]:0x%02x [1]:0x%02x\n",version[0],version[1]);
	uint16_t version_val = version[0]<<8 | version[1];
	if((version_val & 0x00FF) != 0x0012)
	{
		rt_kprintf("MAX17048 not found!\n");
		return -2;
	}
	rt_kprintf("MAX17048 detected, version:0x%04x\n",version_val);
	return res;
}
MSH_CMD_EXPORT(max17048g_init,max17048g init);



// 读取电压
float get_voltage(void) 
{
	return max_read(REG_VCELL) * 0.000078125f;
}
MSH_CMD_EXPORT(get_voltage,get_voltage);

// 读取SOC
float get_soc(void) 
{
	return max_read(REG_SOC) / 256.0f;
}
MSH_CMD_EXPORT(get_soc,get_soc);

// 读取充放电速率
float get_charge_rate(void) 
{
	uint16_t raw = max_read(REG_CRATE);
	int16_t signedValue = (int16_t)raw;
	return signedValue * 0.208f;
}

// 获取充电状态
// 返回: "Charging", "Discharging", "Full", "Idle"
char* get_charge_state(void) 
{
	float rate = get_charge_rate();
	float voltage = get_voltage();
  
	if (rate > 1.0f) 
	{
		return "Charging";
	} 
	else if (rate < -1.0f) 
	{
		return "Discharging";
	} 
	else if (voltage > 4.18f) 
	{
		return "Full";
	} 
	else 
	{
		return "Idle";
	}
}
MSH_CMD_EXPORT(get_charge_state,get_charge_state);

// 清除所有告警（正确方法：只写入低8位）
void clear_alerts(void) 
{
	// 关键修复：STATUS寄存器高8位只读，只能写入0x00FF清除低8位告警
	max_write(REG_STATUS, 0x00FF);
}

// 执行快速启动（关键：在电池充满后执行！）
void quick_start(void) 
{
	max_write(REG_COMMAND, 0x4000);  // Quick Start命令
}

// 打印寄存器（调试用）
void print_registers(void) 
{
	char buffer_str[20];
	
	rt_kprintf("%f\n",3.14533f);
	rt_kprintf("=== MAX17048 Registers ===\n");
	float bat_voltage = get_voltage();
	sprintf(buffer_str,"%.3fV",bat_voltage);
	rt_kprintf("VCELL: 0x%04X %s\n", max_read(REG_VCELL), buffer_str);
	rt_memset(buffer_str,0,sizeof(buffer_str));
	float soc_percent = get_soc();
	sprintf(buffer_str,"%.1f%%",soc_percent);
	
	rt_kprintf("SOC:   0x%04X %s\n", max_read(REG_SOC), buffer_str);
	rt_kprintf("MODE:  0x%04X\n", max_read(REG_MODE));
	rt_kprintf("CONFIG:0x%04X\n", max_read(REG_CONFIG));
	rt_kprintf("STATUS:0x%04X\n", max_read(REG_STATUS));
	rt_kprintf("==========================\n");
	rt_kprintf("charge state %s:\n",get_charge_state());
	
	
}
MSH_CMD_EXPORT(print_registers,print_registers);






#include "gd32f4xx_rcu.h"
//#include <rtthread.h>

// 创建一个FinSH命令，在串口终端输入 "get_freq" 即可查看结果
static void get_freq(int argc, char** argv)
{
    uint32_t sys_freq = rcu_clock_freq_get(CK_SYS);
    uint32_t ahb_freq = rcu_clock_freq_get(CK_AHB);
    uint32_t apb1_freq = rcu_clock_freq_get(CK_APB1);
    uint32_t apb2_freq = rcu_clock_freq_get(CK_APB2);

    rt_kprintf("System Clock (CK_SYS) = %d Hz\r\n", sys_freq);
    rt_kprintf("AHB Clock = %d Hz\r\n", ahb_freq);
    rt_kprintf("APB1 Clock = %d Hz\r\n", apb1_freq);
    rt_kprintf("APB2 Clock = %d Hz\r\n", apb2_freq);
}
MSH_CMD_EXPORT(get_freq, Get system clock frequencies);



