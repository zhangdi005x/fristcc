#ifndef _LCDFONT_H_
#define _LCDFONT_H_

#include <stdint.h>

/* ASCII 字库声明 */
extern const unsigned char ascii_1206[][12];
extern const unsigned char ascii_1608[][16];
extern const unsigned char ascii_2412[][48];
extern const unsigned char ascii_3216[][64];

/* 结构体类型定义（放在头文件，只定义一次） */
typedef struct {
    unsigned char Index[2];
    unsigned char Msk[24];
} typFONT_GB12;

typedef struct {
    unsigned char Index[2];
    unsigned char Msk[32];
} typFONT_GB16;

typedef struct {
    unsigned char Index[2];
    unsigned char Msk[32];
} typFONT_GB20;

typedef struct {
    unsigned char Index[2];
    unsigned char Msk[72];
} typFONT_GB24;

typedef struct {
    unsigned char Index[2];
    unsigned char Msk[128];
} typFONT_GB32;

/* 汉字字库外部声明 */
extern const typFONT_GB12 tfont12[];
extern const uint16_t tfont12_num;

extern const typFONT_GB16 tfont16[];
extern const uint16_t tfont16_num;

extern const typFONT_GB20 tfont20[];
extern const uint16_t tfont20_num;

extern const typFONT_GB24 tfont24[];
extern const uint16_t tfont24_num;

extern const typFONT_GB32 tfont32[];
extern const uint16_t tfont32_num;

/* 查找函数声明 */
const uint8_t* Get_HZ16_Data(const char *hz);
const uint8_t* Get_HZ20_Data(const char *hz);
const uint8_t* Get_HZ24_Data(const char *hz);
const uint8_t* Get_HZ32_Data(const char *hz);
#endif