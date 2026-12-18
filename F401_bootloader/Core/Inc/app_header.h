/*
 * app_header.h
 *
 *  Created on: Nov 9, 2026
 *      Author: joaqu
 */

#ifndef INC_APP_HEADER_H_
#define INC_APP_HEADER_H_

#include <stdint.h>

#define APP_MAGIC   0xA5A5A5A5U

typedef struct
{
    uint32_t magic;
    uint32_t version;
    uint32_t size;
    uint32_t crc;
} app_header_t;

#endif /* INC_APP_HEADER_H_ */
