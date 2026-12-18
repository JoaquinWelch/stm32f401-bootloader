/*
 * bl_update.c
 *  Author: joaqu
 */

#include "main.h"
#include "bl_update.h"
#include "bl_flash.h"
#include "bl_jump.h"
#include "flash_layout.h"

extern UART_HandleTypeDef huart2;     /* created by CubeMX in main.c */

#define ACK    0x79
#define NACK   0x1F
#define CHUNK  256

static void send_byte(uint8_t b) { HAL_UART_Transmit(&huart2, &b, 1, 100); }
static void fail(void)           { HAL_FLASH_Lock(); send_byte(NACK); }

void bootloader_update(void)
{
    uint32_t info[3];        /* [0]=size, [1]=version, [2]=crc  (12 bytes from PC) */
    uint8_t  buf[CHUNK];

    /* Step 1: wait (forever) for the PC to say what's coming */
    if (HAL_UART_Receive(&huart2, (uint8_t *)info, 12, HAL_MAX_DELAY) != HAL_OK) { fail(); return; }
    uint32_t size = info[0], version = info[1], crc = info[2];
    if (size == 0 || size > APP_MAX_SIZE || (size % 4) != 0) { fail(); return; }

    /* Step 2: erase old header + app (old app is now invalid) */
    HAL_FLASH_Unlock();
    if (!bl_flash_erase_app(size)) { fail(); return; }
    send_byte(ACK);

    /* Step 3: receive and write 256 bytes at a time */
    uint32_t addr = APP_START_ADDR, left = size;
    while (left)
    {
        uint32_t n = (left > CHUNK) ? CHUNK : left;
        if (HAL_UART_Receive(&huart2, buf, n, 5000) != HAL_OK) { fail(); return; }
        if (!bl_flash_write(addr, buf, n))                      { fail(); return; }
        addr += n;
        left -= n;
        send_byte(ACK);
    }

    /* Step 4: re-read flash and check the fingerprint */
    if (bl_crc32((const uint8_t *)APP_START_ADDR, size) != crc) { fail(); return; }

    /* Step 5: write the ID card; the app is valid from this moment */
    if (!bl_flash_write_header(size, version, crc)) { fail(); return; }

    HAL_FLASH_Lock();
    send_byte(ACK);
    HAL_Delay(10);           /* let the ACK finish sending */
    NVIC_SystemReset();      /* reboot → bootloader validates → jumps to new app */
}
