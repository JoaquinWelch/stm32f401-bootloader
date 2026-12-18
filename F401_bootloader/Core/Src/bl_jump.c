/*
 * bl_jump.c
 *  Author: joaqu
 */

#include "main.h"
#include "bl_jump.h"
#include "flash_layout.h"
#include "app_header.h"

typedef void (*pFunction)(void);

/* ---------------- CRC32 (same as Python's zlib.crc32) ---------------- */
uint32_t bl_crc32(const uint8_t *p, uint32_t len)
{
    uint32_t crc = 0xFFFFFFFFU;
    while (len--)
    {
        crc ^= *p++;
        for (int k = 0; k < 8; k++)
            crc = (crc >> 1) ^ (0xEDB88320U & -(crc & 1U));
    }
    return ~crc;
}

/* ---------------- App validation ---------------- */
int bootloader_is_app_valid(void)
{
    const app_header_t *hdr = (const app_header_t *)APP_HEADER_ADDR;

    /* 1. Magic: was a header ever written? */
    if (hdr->magic != APP_MAGIC)
        return 1;

    /* 2. Size: is it a believable number? */
    if (hdr->size == 0 || hdr->size > APP_MAX_SIZE)
        return 2;

    /* 3. Stack pointer: must point into RAM */
    uint32_t sp = *(uint32_t *)APP_START_ADDR;
    if (sp < RAM_START || sp > RAM_END)
        return 3;

    /* 4. Reset handler: must point into flash */
    uint32_t reset_handler = *(uint32_t *)(APP_START_ADDR + 4);
    if ((reset_handler & 0xFF000000U) != 0x08000000U)
        return 4;

    /* 5. CRC: is the app exactly what was sent? */
    if (bl_crc32((const uint8_t *)APP_START_ADDR, hdr->size) != hdr->crc)
        return 5;

    return 0;   /* VALID */
}

/* ---------------- Jump ---------------- */
void JumpToApplication(void)
{
    uint32_t  appStack        = *(volatile uint32_t *)APP_START_ADDR;
    uint32_t  appResetHandler = *(volatile uint32_t *)(APP_START_ADDR + 4U);
    pFunction appEntry        = (pFunction)appResetHandler;

    HAL_RCC_DeInit();                    /* clocks back to reset state     */
    HAL_DeInit();                        /* peripherals back to reset state */

    __disable_irq();

    SysTick->CTRL = 0;                   /* stop the 1 ms timer */
    SysTick->LOAD = 0;
    SysTick->VAL  = 0;

    for (uint32_t i = 0; i < 8U; i++)    /* turn off + clear every interrupt */
    {
        NVIC->ICER[i] = 0xFFFFFFFFU;
        NVIC->ICPR[i] = 0xFFFFFFFFU;
    }

    SCB->VTOR = APP_START_ADDR;          /* interrupts now use the app's table */
    __set_MSP(appStack);                 /* app's stack */
    __enable_irq();

    appEntry();                          /* go — never returns */
}
