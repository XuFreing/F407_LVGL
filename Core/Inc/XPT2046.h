#ifndef __XPT2046_H
#define __XPT2046_H

#include "main.h"
#include "stm32f4xx_hal.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "lcd.h"

// 引脚定义（根据实际连接修改）
#define XPT2046_SPI         hspi1
#define XPT2046_CS_PIN      GPIO_PIN_3
#define XPT2046_CS_PORT     GPIOA
#define XPT2046_IRQ_PIN     GPIO_PIN_2
#define XPT2046_IRQ_PORT    GPIOA

// 控制命令位定义
#define XPT2046_CMD_X       0xD0  // 测量X坐标
#define XPT2046_CMD_Y       0x90  // 测量Y坐标
#define XPT2046_CMD_Z1      0xB0  // 测量Z1压力
#define XPT2046_CMD_Z2      0xC0  // 测量Z2压力
#define XPT2046_CMD_VBAT    0xE0  // 测量电池电压
#define XPT2046_CMD_AUX     0xF0  // 测量辅助输入

// 采样精度
#define XPT2046_SAMPLE_TIMES 5    // 采样次数
#define XPT2046_REJECT_TIMES 1    // 去除最大最小值次数

#include "XPT2046.h"

extern SPI_HandleTypeDef hspi1;

static uint16_t XPT2046_ReadData(uint8_t cmd);
static uint16_t XPT2046_ReadAverage(uint8_t cmd);
uint8_t XPT2046_ReadRaw(uint16_t *x, uint16_t *y);
uint8_t XPT2046_Read(uint16_t *x, uint16_t *y);
uint16_t XPT2046_GetPressure(void);
uint8_t XPT2046_IsTouched(void);


#endif
