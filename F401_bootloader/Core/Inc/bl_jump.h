
/*
 * bi_jump.h
 *
 *  Created on: Nov 9, 2026
 *      Author: joaqu
 */

#ifndef INC_BL_JUMP_H_
#define INC_BL_JUMP_H_

#include <stdint.h>

void     JumpToApplication(void);
int      bootloader_is_app_valid(void);
uint32_t bl_crc32(const uint8_t *p, uint32_t len);

#endif /* INC_BL_JUMP_H_ */
