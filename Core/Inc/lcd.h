#ifndef __LCD_H
#define __LCD_H

#include "main.h"
#include "stm32f4xx_hal.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#define	BACKCOLOR	COLOR_BLACK
#define	ROTATE_90 1
// 根据您的FSMC配置（NE1, A1作为RS）
#define LCD_BASE_ADDR        0x6C000000
#define LCD_CMD_ADDR         (*(volatile uint16_t*)LCD_BASE_ADDR)      // A6=0
#define LCD_DATA_ADDR        (*(volatile uint16_t*)(LCD_BASE_ADDR | 0x80)) // A6=1

// LCD尺寸定义
#define LCD_WIDTH           240
#define LCD_HEIGHT          320
#define LCD_PIXEL_COUNT     (LCD_WIDTH * LCD_HEIGHT)

// 颜色定义（RGB565格式）
#define COLOR_BLACK         0x0000
#define COLOR_WHITE         0xFFFF
#define COLOR_RED           0xF800
#define COLOR_GREEN         0x07E0
#define COLOR_BLUE          0x001F
#define COLOR_YELLOW        0xFFE0
#define COLOR_MAGENTA       0xF81F
#define COLOR_CYAN          0x07FF
#define COLOR_GRAY          0x8410
#define COLOR_ORANGE        0xFD20
#define COLOR_PURPLE        0x8010

// 控制引脚定义（请根据实际连接修改）
#define LCD_RESET_PIN       GPIO_PIN_11
#define LCD_RESET_PORT      GPIOA
#define LCD_BL_PIN          GPIO_PIN_15
#define LCD_BL_PORT         GPIOB

// 方向定义
typedef enum {
    LCD_DIRECTION_0 = 0x08,    // 默认方向
    LCD_DIRECTION_90 = 0x68,
    LCD_DIRECTION_180 = 0xB8,
    LCD_DIRECTION_270 = 0xD8
} LCD_Direction;

// 字体结构
typedef struct {
    const uint8_t width;
    const uint8_t height;
    const uint16_t *data;
} FontDef;

// 函数声明
// 初始化函数
void LCD_Init(void);
void LCD_Reset(void);
void LCD_SetRotation(LCD_Direction direction);
void LCD_EnableBacklight(uint8_t enable);

// 基本读写函数
void LCD_WriteCmd(uint16_t cmd);
void LCD_WriteData(uint16_t data);
void LCD_WriteDataMultiple(uint16_t* data, uint32_t count);
uint16_t LCD_ReadData(void);
uint16_t LCD_ReadID(void);

// 显示控制
void LCD_SetWindow(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2);
void LCD_Clear(uint16_t color);
void LCD_ClearWindow(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color);
void LCD_FillRect(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color);
void LCD_DrawPixel(uint16_t x, uint16_t y, uint16_t color);
uint16_t LCD_ReadPixel(uint16_t x, uint16_t y);
void LCD_DrawHLine(uint16_t x, uint16_t y, uint16_t length, uint16_t color);
void LCD_DrawVLine(uint16_t x, uint16_t y, uint16_t length, uint16_t color);
void LCD_DrawLine(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color);
void LCD_DrawRect(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color);
void LCD_DrawCircle(uint16_t x0, uint16_t y0, uint16_t r, uint16_t color);
void LCD_DrawTriangle(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t x3, uint16_t y3, uint16_t color);

// 图片显示
void LCD_DrawImage(uint16_t x, uint16_t y, uint16_t width, uint16_t height, const uint16_t* image);

// 文本显示
void LCD_SetCursor(uint16_t x, uint16_t y);
void LCD_SetTextColor(uint16_t color, uint16_t bgcolor);
void LCD_PutChar(char ch);
void LCD_WriteString(const char* str);
void LCD_Str(uint16_t x, uint16_t y,const char* str,uint16_t color);
void LCD_Printf(uint16_t x, uint16_t y,uint16_t color,const char* format, ...);

#endif // __LCD_H