#include "XPT2046.h"

extern SPI_HandleTypeDef hspi1;

/**
  * @brief  向XPT2046发送/接收数据
  * @param  cmd: 命令字节
  * @retval 读取到的12位ADC值
  */
static uint16_t XPT2046_ReadData(uint8_t cmd) {
    uint8_t tx_buf[3] = {cmd, 0x00, 0x00};  // 发送命令+2个时钟
    uint8_t rx_buf[3] = {0};
    
    // 片选拉低
    HAL_GPIO_WritePin(XPT2046_CS_PORT, XPT2046_CS_PIN, GPIO_PIN_RESET);
    
    // SPI传输
    HAL_SPI_TransmitReceive(&XPT2046_SPI, tx_buf, rx_buf, 3, 100);
    
    // 片选拉高
    HAL_GPIO_WritePin(XPT2046_CS_PORT, XPT2046_CS_PIN, GPIO_PIN_SET);
    
    // 返回12位ADC值 (rx_buf[1]高4位 + rx_buf[2]低8位)
    return ((((rx_buf[1] << 8) | rx_buf[2]) >> 4) & 0x0FFF);
}

/**
  * @brief  读取多次并取平均（带滤波）
  * @param  cmd: 测量命令
  * @retval 滤波后的ADC值
  */
static uint16_t XPT2046_ReadAverage(uint8_t cmd) {
    uint16_t values[XPT2046_SAMPLE_TIMES];
    uint32_t sum = 0;
    
    // 采集多个样本
    for(uint8_t i = 0; i < XPT2046_SAMPLE_TIMES; i++) {
        values[i] = XPT2046_ReadData(cmd);
    }
    
    // 排序（冒泡排序）
    for(uint8_t i = 0; i < XPT2046_SAMPLE_TIMES - 1; i++) {
        for(uint8_t j = 0; j < XPT2046_SAMPLE_TIMES - 1 - i; j++) {
            if(values[j] > values[j+1]) {
                uint16_t temp = values[j];
                values[j] = values[j+1];
                values[j+1] = temp;
            }
        }
    }
    
    // 去除最大最小值
    for(uint8_t i = XPT2046_REJECT_TIMES; i < XPT2046_SAMPLE_TIMES - XPT2046_REJECT_TIMES; i++) {
        sum += values[i];
    }
    
    return sum / (XPT2046_SAMPLE_TIMES - 2 * XPT2046_REJECT_TIMES);
}
/**
  * @brief  读取原始坐标
  * @param  x: X坐标指针
  * @param  y: Y坐标指针
  * @retval 是否有触摸
  */
uint8_t XPT2046_ReadRaw(uint16_t *x, uint16_t *y) {
    // 检查触摸（读取压力）
    uint16_t z1 = XPT2046_ReadAverage(XPT2046_CMD_Z1);
    uint16_t z2 = XPT2046_ReadAverage(XPT2046_CMD_Z2);
    // 计算压力值
    uint16_t pressure = z1 + 4095 - z2;
    
    // 压力阈值判断（可根据需要调整）
    if(pressure < 50) {  // 无触摸
        return 0;
    }
    
    // 读取坐标
    *x = XPT2046_ReadAverage(XPT2046_CMD_X);
    *y = XPT2046_ReadAverage(XPT2046_CMD_Y);
    
    return 1;
}

/**
  * @brief  读取转换后的屏幕坐标
  * @param  x: 屏幕X坐标指针
  * @param  y: 屏幕Y坐标指针
  * @retval 是否有触摸
  */
uint8_t XPT2046_Read(uint16_t *x, uint16_t *y) {
    uint16_t raw_x, raw_y;
    
    if(!XPT2046_ReadRaw(&raw_x, &raw_y)) {
        return 0;
    }
    if(raw_x < 100)	raw_x = 100;
		if(raw_y < 100)	raw_y = 100;
    // 坐标转换（根据校准参数）
    int32_t screen_x = (int32_t)(raw_x - 100) * 240 / 1800;
    int32_t screen_y = (int32_t)(raw_y - 100) * 320 / 1800;
    
    // 边界限制
    if(screen_x < 0) screen_x = 0;
    if(screen_x >= LCD_WIDTH) screen_x = LCD_WIDTH - 1;
    if(screen_y < 0) screen_y = 0;
    if(screen_y >= LCD_HEIGHT) screen_y = LCD_HEIGHT - 1;
    
    *x = (uint16_t)screen_x;
    *y = (uint16_t)screen_y;
    
    return 1;
}
/**
  * @brief  检测触摸压力
  * @retval 压力值（0-4095，值越小压力越大）
  */
uint16_t XPT2046_GetPressure(void) {
    uint16_t z1 = XPT2046_ReadAverage(XPT2046_CMD_Z1);
    uint16_t z2 = XPT2046_ReadAverage(XPT2046_CMD_Z2);
    
    if(z1 == 0) return 0;
    return z1 + 4095 - z2;
}

/**
  * @brief  检查是否被触摸（简单版）
  * @retval 1-触摸，0-无触摸
  */
uint8_t XPT2046_IsTouched(void) {
    uint16_t pressure = XPT2046_GetPressure();
    return (pressure < 1000) ? 1 : 0;  // 阈值可调
}
