/*
 * flash_layout.h
 *
 *  Created on: Nov 9, 2026
 *      Author: joaqu
 */

#ifndef INC_FLASH_LAYOUT_H_
#define INC_FLASH_LAYOUT_H_

#include <stdint.h>

/* ---------- Flash (F401RE, 512 KB) ---------- */
#define BL_START_ADDR     0x08000000U       /* Sector 0, 16 KB          */
#define APP_HEADER_ADDR   0x08004000U       /* Start of sector 1, 1 KB  */
#define APP_START_ADDR    0x08004400U       /* App, up to 495 KB        */
#define APP_MAX_SIZE      (495U * 1024U)

/* ---------- RAM (96 KB) ---------- */
#define RAM_START         0x20000000U
#define RAM_END           0x20018000U

/* ---------- OTA flag (last 16 bytes of RAM, outside both programs) ---------- */
#define OTA_FLAG_ADDR     0x20017FF0U
#define OTA_FLAG_MAGIC    0xB007F1A6U
#define OTA_FLAG          (*(volatile uint32_t *)OTA_FLAG_ADDR)

#endif /* INC_FLASH_LAYOUT_H_ */
