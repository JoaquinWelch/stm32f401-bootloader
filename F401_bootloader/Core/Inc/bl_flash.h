/*
 * bl_flash.h
 *
 *  Created on: Nov 9, 2026
 *      Author: joaqu
 */

#ifndef INC_BL_FLASH_H_
#define INC_BL_FLASH_H_

#include <stdint.h>

int bl_flash_erase_app(uint32_t app_size);
int bl_flash_write(uint32_t addr, const uint8_t *data, uint32_t len);
int bl_flash_write_header(uint32_t size, uint32_t version, uint32_t crc);

#endif /* INC_BL_FLASH_H_ */
