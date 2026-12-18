#ifndef INC_FLASH_LAYOUT_H_
#define INC_FLASH_LAYOUT_H_

#include <stdint.h>

#define BL_START_ADDR     0x08000000U
#define APP_HEADER_ADDR   0x08004000U
#define APP_START_ADDR    0x08004400U
#define APP_MAX_SIZE      (495U * 1024U)

#define RAM_START         0x20000000U
#define RAM_END           0x20018000U

#define OTA_FLAG_ADDR     0x20017FF0U
#define OTA_FLAG_MAGIC    0xB007F1A6U
#define OTA_FLAG          (*(volatile uint32_t *)OTA_FLAG_ADDR)

#endif /* INC_FLASH_LAYOUT_H_ */
