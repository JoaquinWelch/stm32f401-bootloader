/*
 * bl_flash.c
 *
 *  Created on: Nov 9, 2026
 *      Author: joaqu
 */

/*
 * bl_flash.c
 *  Author: joaqu
 */

#include "main.h"
#include "bl_flash.h"
#include "flash_layout.h"
#include "app_header.h"
#include <string.h>
#include <stddef.h>

/* F401RE sectors: 0-3 = 16 KB, 4 = 64 KB, 5-7 = 128 KB */
static uint32_t sector_of(uint32_t addr)
{
    if (addr < 0x08008000U) return FLASH_SECTOR_1;
    if (addr < 0x0800C000U) return FLASH_SECTOR_2;
    if (addr < 0x08010000U) return FLASH_SECTOR_3;
    if (addr < 0x08020000U) return FLASH_SECTOR_4;
    if (addr < 0x08040000U) return FLASH_SECTOR_5;
    if (addr < 0x08060000U) return FLASH_SECTOR_6;
    return FLASH_SECTOR_7;
}

/* Erase header + app. Returns 1 on success. */
int bl_flash_erase_app(uint32_t app_size)
{
    uint32_t err;
    FLASH_EraseInitTypeDef e = {
        .TypeErase    = FLASH_TYPEERASE_SECTORS,
        .Sector       = FLASH_SECTOR_1,
        .NbSectors    = sector_of(APP_START_ADDR + app_size - 1) - FLASH_SECTOR_1 + 1,
        .VoltageRange = FLASH_VOLTAGE_RANGE_3       /* 3.3 V board: 32-bit writes */
    };
    return HAL_FLASHEx_Erase(&e, &err) == HAL_OK;
}

/* Write len bytes (multiple of 4). Returns 1 on success. */
int bl_flash_write(uint32_t addr, const uint8_t *data, uint32_t len)
{
    for (uint32_t i = 0; i < len; i += 4)
    {
        uint32_t word;
        memcpy(&word, &data[i], 4);
        if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, addr + i, word) != HAL_OK)
            return 0;
    }
    return 1;
}

/* Write the header, magic LAST. Returns 1 on success. */
int bl_flash_write_header(uint32_t size, uint32_t version, uint32_t crc)
{
    uint32_t b = APP_HEADER_ADDR;
    return HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, b + offsetof(app_header_t, version), version)   == HAL_OK &&
           HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, b + offsetof(app_header_t, size),    size)      == HAL_OK &&
           HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, b + offsetof(app_header_t, crc),     crc)       == HAL_OK &&
           HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, b + offsetof(app_header_t, magic),   APP_MAGIC) == HAL_OK;
}
