/*
 * Lxp
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2026-06-16     Lxp          the first version
 */

#include <fal.h>
#include "gd32f4xx.h"
#include "gd32f4xx_fmc.h"


/* base address of the flash sectors */
#define ADDR_FLASH_SECTOR_0      ((rt_uint32_t)0x08000000) /* Base address of Sector 0, 16 K bytes   */
#define ADDR_FLASH_SECTOR_1      ((rt_uint32_t)0x08004000) /* Base address of Sector 1, 16 K bytes   */
#define ADDR_FLASH_SECTOR_2      ((rt_uint32_t)0x08008000) /* Base address of Sector 2, 16 K bytes   */
#define ADDR_FLASH_SECTOR_3      ((rt_uint32_t)0x0800C000) /* Base address of Sector 3, 16 K bytes   */
#define ADDR_FLASH_SECTOR_4      ((rt_uint32_t)0x08010000) /* Base address of Sector 4, 64 K bytes   */
#define ADDR_FLASH_SECTOR_5      ((rt_uint32_t)0x08020000) /* Base address of Sector 5, 128 K bytes  */
#define ADDR_FLASH_SECTOR_6      ((rt_uint32_t)0x08040000) /* Base address of Sector 6, 128 K bytes  */
#define ADDR_FLASH_SECTOR_7      ((rt_uint32_t)0x08060000) /* Base address of Sector 7, 128 K bytes  */ //GD32F405RET6,512K Flash到此结束
#if 0
#define ADDR_FLASH_SECTOR_8      ((rt_uint32_t)0x08080000) /* Base address of Sector 8, 128 K bytes  */
#define ADDR_FLASH_SECTOR_9      ((rt_uint32_t)0x080A0000) /* Base address of Sector 9, 128 K bytes  */
#define ADDR_FLASH_SECTOR_10     ((rt_uint32_t)0x080C0000) /* Base address of Sector 10, 128 K bytes */
#define ADDR_FLASH_SECTOR_11     ((rt_uint32_t)0x080E0000) /* Base address of Sector 11, 128 K bytes */
#endif

/* GD32F405RET6 Flash扇区分布 */
#define FLASH_Sector_0 		(16 * 1024)       /* 扇区0: 16KB */
#define FLASH_Sector_1 		(16 * 1024)       /* 扇区1: 16KB */
#define FLASH_Sector_2 		(16 * 1024)       /* 扇区2: 16KB */
#define FLASH_Sector_3 		(16 * 1024)       /* 扇区3: 16KB */
#define FLASH_Sector_4 		(64 * 1024)       /* 扇区4: 64KB */
#define FLASH_Sector_5 		(128 * 1024)      /* 扇区5: 128KB */
#define FLASH_Sector_6 		(128 * 1024)      /* 扇区6: 128KB */
#define FLASH_Sector_7 		(128 * 1024)      /* 扇区7: 128KB */



/**
 * Get the sector of size
 *
 * @param address flash address
 *
 * @return sector size
 */
static rt_uint32_t gd32_get_sector(rt_uint32_t address)
{
    rt_uint32_t sector_size = 0;
    if ((address < ADDR_FLASH_SECTOR_1) && (address >= ADDR_FLASH_SECTOR_0))
    {
        sector_size = FLASH_Sector_0;
    }
    else if ((address < ADDR_FLASH_SECTOR_2) && (address >= ADDR_FLASH_SECTOR_1))
    {
        sector_size = FLASH_Sector_1;
    }
    else if ((address < ADDR_FLASH_SECTOR_3) && (address >= ADDR_FLASH_SECTOR_2))
    {
        sector_size = FLASH_Sector_2;
    }
    else if ((address < ADDR_FLASH_SECTOR_4) && (address >= ADDR_FLASH_SECTOR_3))
    {
        sector_size = FLASH_Sector_3;
    }
    else if ((address < ADDR_FLASH_SECTOR_5) && (address >= ADDR_FLASH_SECTOR_4))
    {
        sector_size = FLASH_Sector_4;
    }
    else if ((address < ADDR_FLASH_SECTOR_6) && (address >= ADDR_FLASH_SECTOR_5))
    {
        sector_size = FLASH_Sector_5;
    }
    else if ((address < ADDR_FLASH_SECTOR_7) && (address >= ADDR_FLASH_SECTOR_6))
    {
        sector_size = FLASH_Sector_6;
    }
    else
    {
        sector_size = FLASH_Sector_7;
    }		
    return sector_size;
}


static uint32_t get_sector_num(uint32_t address)
{
	uint32_t sector_num = 0;
    if ((address < ADDR_FLASH_SECTOR_1) && (address >= ADDR_FLASH_SECTOR_0))
    {
        sector_num = CTL_SECTOR_NUMBER_0;
    }
    else if ((address < ADDR_FLASH_SECTOR_2) && (address >= ADDR_FLASH_SECTOR_1))
    {
        sector_num = CTL_SECTOR_NUMBER_1;
    }
    else if ((address < ADDR_FLASH_SECTOR_3) && (address >= ADDR_FLASH_SECTOR_2))
    {
        sector_num = CTL_SECTOR_NUMBER_2;
    }
    else if ((address < ADDR_FLASH_SECTOR_4) && (address >= ADDR_FLASH_SECTOR_3))
    {
        sector_num = CTL_SECTOR_NUMBER_3;
    }
    else if ((address < ADDR_FLASH_SECTOR_5) && (address >= ADDR_FLASH_SECTOR_4))
    {
        sector_num = CTL_SECTOR_NUMBER_4;
    }
    else if ((address < ADDR_FLASH_SECTOR_6) && (address >= ADDR_FLASH_SECTOR_5))
    {
        sector_num = CTL_SECTOR_NUMBER_5;
    }
    else if ((address < ADDR_FLASH_SECTOR_7) && (address >= ADDR_FLASH_SECTOR_6))
    {
        sector_num = CTL_SECTOR_NUMBER_6;
    }
    else
    {
        sector_num = CTL_SECTOR_NUMBER_7;
    }	
	return sector_num;
}


static int init(void)
{
    /* do nothing now */
	return 0;
}

static int read(long offset, rt_uint8_t *buf, rt_size_t size)
{
    rt_size_t i;
    rt_uint32_t addr = gd32f4_onchip_flash.addr + offset;
    for (i = 0; i < size; i++, addr++, buf++)
    {
        *buf = *(rt_uint8_t *) addr;
    }
    return size;
}

//static int write(long offset, const rt_uint8_t *buf, rt_size_t size)
//{
//    rt_size_t i;
//    rt_uint32_t read_data;
//    rt_uint32_t addr = gd32f4_onchip_flash.addr + offset;
//	fmc_state_enum status;
//	fmc_unlock();
//    for (i = 0; i < size; i++, buf++, addr++)
//    {
//        /* write data */
//		status = fmc_byte_program(addr,*buf);
//        read_data = *(rt_uint8_t *) addr;
//		if(status != FMC_READY)
//		{
//			fmc_lock();
//			rt_kprintf("write ERROR,addr: 0x%08x\n",addr);
//			return -1;
//		}		
////        /* check data */
////        if (read_data != *buf)
////        {
////			rt_kprintf("write ERROR,addr: 0x%08x\n",addr);
////            return -1;
////        }
//    }
//	fmc_lock();
//    return size;
//}


static int write(long offset, const rt_uint8_t *buf, rt_size_t size)
{
    uint32_t addr = gd32f4_onchip_flash.addr + offset;
    rt_size_t remain = size;
    fmc_state_enum status;

    fmc_unlock();

    // ---------- 1. 处理头部：补全到 4 字节对齐 ----------
    while (remain > 0 && (addr & 0x03)) {
        status = fmc_byte_program(addr, *buf);
        if (status != FMC_READY) {
            fmc_lock();
            return -1;
        }
        addr++;
        buf++;
        remain--;
    }

    // ---------- 2. 核心：按字（4字节）编程 ----------
    while (remain >= 4) {
        uint32_t word_data;
        // 从缓冲区复制 4 个字节到 word_data（避免对齐问题）
        rt_memcpy(&word_data, buf, 4);
        status = fmc_word_program(addr, word_data);
        if (status != FMC_READY) {
            fmc_lock();
            return -1;
        }
        addr += 4;
        buf += 4;
        remain -= 4;
    }

    // ---------- 3. 处理尾部：剩余不足 4 字节 ----------
    while (remain > 0) {
        status = fmc_byte_program(addr, *buf);
        if (status != FMC_READY) {
            fmc_lock();
            return -1;
        }
        addr++;
        buf++;
        remain--;
    }

    fmc_lock();
    return size;
}


static int erase(long offset, rt_size_t size)
{
	uint32_t addr     = gd32f4_onchip_flash.addr + offset;
	uint32_t end_addr = addr + size;
	uint32_t sector_size = 0;
	uint32_t sector_num;
	fmc_state_enum status;
	fmc_unlock();
	while(addr < end_addr)
	{
		//根据地址判断所属扇区并获取其大小
		sector_size = gd32_get_sector(addr);
		//获取该扇区编号
		sector_num = get_sector_num(addr);
		//擦除该扇区
		status = fmc_sector_erase(sector_num);
		if(status != FMC_READY)
		{
			fmc_lock();
			rt_kprintf("erase ERROR,addr: 0x%08x\n",addr);
			return -1;
		}
		addr += sector_size; //移动到下一个扇区
	}
	fmc_lock();
	return size;
}

const struct fal_flash_dev gd32f4_onchip_flash =
{
    .name       = "gd32_onchip",
    .addr       = FLASH_BASE,
    .len        = 512*1024,
    .blk_size   = 128*1024,  //Flash 块/扇区大小（因为GD32F4各块大小不均匀，所以擦除粒度为最大块的大小：128K）。
    .ops        = {init, read, write, erase},
    .write_gran = 8
};

