#include "lcd.h"
#include "lcd_fonts.h"
#include <stdarg.h>

extern DMA_HandleTypeDef hdma_memtomem_dma2_stream0;

// 全局变量
static uint16_t textColor = COLOR_WHITE;
static uint16_t bgColor = COLOR_BLACK;
static uint16_t cursorX = 0;
static uint16_t cursorY = 0;
static struct FontDef* currentFont = &Font_8x16;
static uint16_t LCD_Txbuff[1024];

// ==================== 基本读写函数 ====================

// 写命令
void LCD_WriteCmd(uint16_t cmd) {
    LCD_CMD_ADDR = cmd;
}

// 写数据
void LCD_WriteData(uint16_t data) {
    LCD_DATA_ADDR = data;
}

// 批量写数据（优化版本）
void LCD_WriteDataMultiple(uint16_t* data, uint32_t count) {
    while(count--) {
        LCD_DATA_ADDR = *data++;
    }
}

// 读数据
uint16_t LCD_ReadData(void) {
    volatile uint16_t dummy;
    dummy = LCD_DATA_ADDR;  // 读取dummy数据
    return LCD_DATA_ADDR;
}

// 读取LCD ID
uint16_t LCD_ReadID(void) {
    LCD_WriteCmd(0xD3);
    uint16_t id1 = LCD_ReadData();
    uint16_t id2 = LCD_ReadData();
    uint16_t id3 = LCD_ReadData();
    
    return (id3 << 16) | (id2 << 8) | id1;
}

// ==================== 硬件复位 ====================

void LCD_Reset(void) {
    // 复位序列
    HAL_GPIO_WritePin(LCD_RESET_PORT, LCD_RESET_PIN, GPIO_PIN_RESET);
    HAL_Delay(20);
    HAL_GPIO_WritePin(LCD_RESET_PORT, LCD_RESET_PIN, GPIO_PIN_SET);
    HAL_Delay(120);
}

// ==================== 背光控制 ====================

void LCD_EnableBacklight(uint8_t enable) {
    if(enable) {
        HAL_GPIO_WritePin(LCD_BL_PORT, LCD_BL_PIN, GPIO_PIN_SET);
    } else {                
        HAL_GPIO_WritePin(LCD_BL_PORT, LCD_BL_PIN, GPIO_PIN_RESET);
    }
}

// ==================== 设置显示窗口 ====================

void LCD_SetWindow(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2) {
    // 设置X坐标
    LCD_WriteCmd(0x2A);
    LCD_WriteData(x1 >> 8);
    LCD_WriteData(x1 & 0xFF);
    LCD_WriteData(x2 >> 8);
    LCD_WriteData(x2 & 0xFF);
    
    // 设置Y坐标
    LCD_WriteCmd(0x2B);
    LCD_WriteData(y1 >> 8);
    LCD_WriteData(y1 & 0xFF);
    LCD_WriteData(y2 >> 8);
    LCD_WriteData(y2 & 0xFF);
    
    // 开始写入GRAM
    LCD_WriteCmd(0x2C);
}

// ==================== ILI9341初始化序列 ====================

void LCD_Init(void) {
    // 硬件复位
    LCD_Reset();
    
    // 开启背光
    LCD_EnableBacklight(1);
    
		LCD_WriteCmd(0xCF);  
		LCD_WriteData(0x00); 
		LCD_WriteData(0xC9); //C1 
		LCD_WriteData(0X30); 
		LCD_WriteCmd(0xED);  
		LCD_WriteData(0x64); 
		LCD_WriteData(0x03); 
		LCD_WriteData(0X12); 
		LCD_WriteData(0X81); 
		LCD_WriteCmd(0xE8);  
		LCD_WriteData(0x85); 
		LCD_WriteData(0x10); 
		LCD_WriteData(0x7A); 
		LCD_WriteCmd(0xCB);  
		LCD_WriteData(0x39); 
		LCD_WriteData(0x2C); 
		LCD_WriteData(0x00); 
		LCD_WriteData(0x34); 
		LCD_WriteData(0x02); 
		LCD_WriteCmd(0xF7);  
		LCD_WriteData(0x20); 
		LCD_WriteCmd(0xEA);  
		LCD_WriteData(0x00); 
		LCD_WriteData(0x00); 
		LCD_WriteCmd(0xC0);    //Power control 
		LCD_WriteData(0x1B);   //VRH[5:0] 
		LCD_WriteCmd(0xC1);    //Power control 
		LCD_WriteData(0x00);   //SAP[2:0];BT[3:0] 01 
		LCD_WriteCmd(0xC5);    //VCM control 
		LCD_WriteData(0x30); 	 //3F
		LCD_WriteData(0x30); 	 //3C
		LCD_WriteCmd(0xC7);    //VCM control2 
		LCD_WriteData(0XB7); 
		LCD_WriteCmd(0x36);    // Memory Access Control 
		LCD_WriteData(0x08); 
		LCD_WriteCmd(0x3A);   
		LCD_WriteData(0x55); 
		LCD_WriteCmd(0xB1);   
		LCD_WriteData(0x00);   
		LCD_WriteData(0x1A); 
		LCD_WriteCmd(0xB6);    // Display Function Control 
		LCD_WriteData(0x0A); 
		LCD_WriteData(0xA2); 
		LCD_WriteCmd(0xF2);    // 3Gamma Function Disable 
		LCD_WriteData(0x00); 
		LCD_WriteCmd(0x26);    //Gamma curve selected 
		LCD_WriteData(0x01); 
		LCD_WriteCmd(0xE0);    //Set Gamma 
		LCD_WriteData(0x0F); 
		LCD_WriteData(0x2A); 
		LCD_WriteData(0x28); 
		LCD_WriteData(0x08); 
		LCD_WriteData(0x0E); 
		LCD_WriteData(0x08); 
		LCD_WriteData(0x54); 
		LCD_WriteData(0XA9); 
		LCD_WriteData(0x43); 
		LCD_WriteData(0x0A); 
		LCD_WriteData(0x0F); 
		LCD_WriteData(0x00); 
		LCD_WriteData(0x00); 
		LCD_WriteData(0x00); 
		LCD_WriteData(0x00); 		 
		LCD_WriteCmd(0XE1);    //Set Gamma 
		LCD_WriteData(0x00); 
		LCD_WriteData(0x15); 
		LCD_WriteData(0x17); 
		LCD_WriteData(0x07); 
		LCD_WriteData(0x11); 
		LCD_WriteData(0x06); 
		LCD_WriteData(0x2B); 
		LCD_WriteData(0x56); 
		LCD_WriteData(0x3C); 
		LCD_WriteData(0x05); 
		LCD_WriteData(0x10); 
		LCD_WriteData(0x0F); 
		LCD_WriteData(0x3F); 
		LCD_WriteData(0x3F); 
		LCD_WriteData(0x0F); 
		LCD_WriteCmd(0x2B); 
		LCD_WriteData(0x00);
		LCD_WriteData(0x00);
		LCD_WriteData(0x01);
		LCD_WriteData(0x3f);
		LCD_WriteCmd(0x2A); 
		LCD_WriteData(0x00);
		LCD_WriteData(0x00);
		LCD_WriteData(0x00);
		LCD_WriteData(0xef);	 
		LCD_WriteCmd(0x11); //Exit Sleep
		HAL_Delay(120);
		LCD_WriteCmd(0x29); //display on
    HAL_Delay(100);
#if ROTATE_90    
    // 设置默认方向
    LCD_SetRotation(LCD_DIRECTION_90);
#else
		LCD_SetRotation(LCD_DIRECTION_0);
#endif
    // 清屏
    LCD_Clear(BACKCOLOR);

    // 设置默认字体和颜色
    LCD_SetTextColor(COLOR_WHITE, BACKCOLOR);
    LCD_SetCursor(0, 0);
    
}

// ==================== 方向设置 ====================

void LCD_SetRotation(LCD_Direction direction) {
    LCD_WriteCmd(0x36);
    LCD_WriteData(direction);
	
}

// ==================== 基本绘图函数 ====================

// 清屏
void LCD_Clear(uint16_t color) {
    LCD_SetWindow(0, 0, LCD_WIDTH-1, LCD_HEIGHT-1);
    
    for(uint32_t i = 0; i < LCD_PIXEL_COUNT; i++) {
        LCD_WriteData(color);
    }
}

// 清除指定区域
void LCD_ClearWindow(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color) {
    if(x1 >= LCD_WIDTH || y1 >= LCD_HEIGHT) return;
    if(x2 >= LCD_WIDTH) x2 = LCD_WIDTH - 1;
    if(y2 >= LCD_HEIGHT) y2 = LCD_HEIGHT - 1;
    
    uint16_t width = x2 - x1 + 1;
    uint16_t height = y2 - y1 + 1;
    
    LCD_SetWindow(x1, y1, x2, y2);
    
    for(uint32_t i = 0; i < width * height; i++) {
        LCD_WriteData(color);
    }
}

// 填充矩形
void LCD_FillRect(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color) {
    if(x >= LCD_WIDTH || y >= LCD_HEIGHT) return;
    
    uint16_t x2 = x + width - 1;
    uint16_t y2 = y + height - 1;
    
    if(x2 >= LCD_WIDTH) x2 = LCD_WIDTH - 1;
    if(y2 >= LCD_HEIGHT) y2 = LCD_HEIGHT - 1;
    
    LCD_SetWindow(x, y, x2, y2);
    
    uint32_t pixelCount = (x2 - x + 1) * (y2 - y + 1);
    
    for(uint32_t i = 0; i < pixelCount; i++) {
        LCD_WriteData(color);
    }
}

// 画单个像素
void LCD_DrawPixel(uint16_t x, uint16_t y, uint16_t color) {
    if(x >= LCD_WIDTH || y >= LCD_HEIGHT) return;
    
    LCD_SetWindow(x, y, x, y);
    LCD_WriteData(color);
}

// 读像素颜色
uint16_t LCD_ReadPixel(uint16_t x, uint16_t y) {
    if(x >= LCD_WIDTH || y >= LCD_HEIGHT) return 0;
    
    // 设置读取位置
    LCD_WriteCmd(0x2A);
    LCD_WriteData(x >> 8);
    LCD_WriteData(x & 0xFF);
    LCD_WriteData(x >> 8);
    LCD_WriteData(x & 0xFF);
    
    LCD_WriteCmd(0x2B);
    LCD_WriteData(y >> 8);
    LCD_WriteData(y & 0xFF);
    LCD_WriteData(y >> 8);
    LCD_WriteData(y & 0xFF);
    
    LCD_WriteCmd(0x2E);  // 读内存命令
    
    volatile uint16_t dummy = LCD_ReadData();  // 丢弃第一个数据
    return LCD_ReadData();
}

// 画水平线
void LCD_DrawHLine(uint16_t x, uint16_t y, uint16_t length, uint16_t color) {
    if(y >= LCD_HEIGHT) return;
    
    uint16_t x2 = x + length - 1;
    if(x2 >= LCD_WIDTH) x2 = LCD_WIDTH - 1;
    
    LCD_SetWindow(x, y, x2, y);
    
    for(uint16_t i = 0; i < length; i++) {
        LCD_WriteData(color);
    }
}

// 画垂直线
void LCD_DrawVLine(uint16_t x, uint16_t y, uint16_t length, uint16_t color) {
    if(x >= LCD_WIDTH) return;
    
    uint16_t y2 = y + length - 1;
    if(y2 >= LCD_HEIGHT) y2 = LCD_HEIGHT - 1;
    
    LCD_SetWindow(x, y, x, y2);
    
    for(uint16_t i = 0; i < length; i++) {
        LCD_WriteData(color);
    }
}

// 画矩形框
void LCD_DrawRect(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color) {
    LCD_DrawHLine(x, y, width, color);              // 上边
    LCD_DrawHLine(x, y + height - 1, width, color); // 下边
    LCD_DrawVLine(x, y, height, color);             // 左边
    LCD_DrawVLine(x + width - 1, y, height, color); // 右边
}

// 画线（Bresenham算法）
void LCD_DrawLine(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color) {
    int16_t dx = abs(x2 - x1);
    int16_t dy = abs(y2 - y1);
    int16_t sx = (x1 < x2) ? 1 : -1;
    int16_t sy = (y1 < y2) ? 1 : -1;
    int16_t err = dx - dy;
    
    while(1) {
        LCD_DrawPixel(x1, y1, color);
        
        if(x1 == x2 && y1 == y2) break;
        
        int16_t e2 = 2 * err;
        if(e2 > -dy) {
            err -= dy;
            x1 += sx;
        }
        if(e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}

// 画圆（中点圆算法）
void LCD_DrawCircle(uint16_t x0, uint16_t y0, uint16_t r, uint16_t color) {
    int16_t x = 0;
    int16_t y = r;
    int16_t d = 3 - 2 * r;
    
    while(x <= y) {
        LCD_DrawPixel(x0 + x, y0 + y, color);
        LCD_DrawPixel(x0 - x, y0 + y, color);
        LCD_DrawPixel(x0 + x, y0 - y, color);
        LCD_DrawPixel(x0 - x, y0 - y, color);
        LCD_DrawPixel(x0 + y, y0 + x, color);
        LCD_DrawPixel(x0 - y, y0 + x, color);
        LCD_DrawPixel(x0 + y, y0 - x, color);
        LCD_DrawPixel(x0 - y, y0 - x, color);
        
        if(d < 0) {
            d = d + 4 * x + 6;
        } else {
            d = d + 4 * (x - y) + 10;
            y--;
        }
        x++;
    }
}

// 画三角形
void LCD_DrawTriangle(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, 
                      uint16_t x3, uint16_t y3, uint16_t color) {
    LCD_DrawLine(x1, y1, x2, y2, color);
    LCD_DrawLine(x2, y2, x3, y3, color);
    LCD_DrawLine(x3, y3, x1, y1, color);
}

// ==================== 图片显示 ====================

void LCD_DrawImage(uint16_t x, uint16_t y, uint16_t width, uint16_t height, const uint16_t* image) {
    if(x >= LCD_WIDTH || y >= LCD_HEIGHT) return;
    
    uint16_t x2 = x + width - 1;
    uint16_t y2 = y + height - 1;
    
    if(x2 >= LCD_WIDTH) x2 = LCD_WIDTH - 1;
    if(y2 >= LCD_HEIGHT) y2 = LCD_HEIGHT - 1;
    
    uint16_t actualWidth = x2 - x + 1;
    uint16_t actualHeight = y2 - y + 1;
    
    LCD_SetWindow(x, y, x2, y2);
    LCD_WriteDataMultiple((uint16_t*)image, actualWidth * actualHeight);
}

// ==================== 文本显示函数 ====================

// 设置光标位置
void LCD_SetCursor(uint16_t x, uint16_t y) {
    cursorX = x;
    cursorY = y;
}

// 设置文本颜色
void LCD_SetTextColor(uint16_t color, uint16_t bgcolor) {
    textColor = color;
    bgColor = bgcolor;
}

// 显示单个字符
void LCD_PutChar(char ch) {
    if(ch == '\n') {
        cursorX = 0;
        cursorY += currentFont->height;
        return;
    }
    
    if(ch == '\r') {
        cursorX = 0;
        return;
    }
    
    if(ch == '\t') {
        cursorX += currentFont->width * 4;
        return;
    }
    
    // 检查是否超出屏幕
    if(cursorX + currentFont->width > LCD_WIDTH) {
        cursorX = 0;
        cursorY += currentFont->height;
    }
    
    if(cursorY + currentFont->height > LCD_HEIGHT) {
        // 可以添加滚动或清屏逻辑
        cursorY = 0;
    }
    
    // 绘制字符
    uint8_t charIndex = ch - 32;  // 转换到数组索引
    if (charIndex >= 95) {
        charIndex = 0;  // 超出范围显示空格
    }
    const unsigned char* fontData = Font8x16[charIndex];
    
    for(uint8_t row = 0; row < currentFont->height; row++) {
        uint8_t rowData = fontData[row];
        
        for(uint8_t col = 0; col < currentFont->width; col++) {
            if(rowData & (1 << col)) {
                LCD_DrawPixel(cursorX + col, cursorY + row, textColor);
            } else if(bgColor != 0xFFFF) {  // 0xFFFF表示透明背景
                LCD_DrawPixel(cursorX + col, cursorY + row, bgColor);
            }
        }
    }
    
    cursorX += currentFont->width;
}

// 显示字符串
void LCD_WriteString(const char* str) {
    while(*str) {
        LCD_PutChar(*str++);
    }
}
void LCD_Str(uint16_t x, uint16_t y,const char* str,uint16_t color)
{
	LCD_SetCursor(x, y);		
	LCD_SetTextColor(color,BACKCOLOR);
	LCD_WriteString(str);	
}
// 格式化输出（简化版）
void LCD_Printf(uint16_t x, uint16_t y,uint16_t color,const char* format, ...) {
    char buffer[128];
    va_list args;
    
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    
	LCD_Str(x,y,buffer,color);
}
