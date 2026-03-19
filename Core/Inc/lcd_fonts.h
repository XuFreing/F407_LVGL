#ifndef __LCD_FONTS_H
#define __LCD_FONTS_H

#include "main.h"

// 字体结构体
typedef struct FontDef{
    const uint8_t width;
    const uint8_t height;
};
extern struct FontDef Font_8x16;
extern const unsigned char Font8x16[95][16];

#endif