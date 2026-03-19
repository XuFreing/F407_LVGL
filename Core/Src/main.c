/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "dma.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "fsmc.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "lcd.h"
#include "string.h"
#include "XPT2046.h"
#include "./lvgl/src/hal/lv_hal_tick.h"
#include "lvgl.h"
#include "lv_port_disp.h"
#include "lv_port_indev.h"
#include "lv_demo_widgets.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
char LCD_Disbuf[256];
volatile uint16_t num = 0;
uint16_t touch_x = 0,touch_y = 0;
uint8_t touch_flag = 0;
static lv_obj_t * scr;
lv_obj_t * arc;
/* USER CODE END 0 */
static void btn_event_cb(lv_event_t * e)
{
		if(!arc) return;
    /* 可选：获取事件代码 */
    lv_event_code_t code = lv_event_get_code(e);
    
    /* 可选：获取触发事件的对象 */
    lv_obj_t * btn = lv_event_get_target(e);
    
    /* 修改圆弧的样式 */
    lv_obj_set_style_arc_width(arc, 30, LV_PART_MAIN);
    lv_obj_set_style_arc_color(arc, lv_color_hex(0xFF0000), LV_PART_MAIN);
    
    /* 刷新显示 */
    lv_obj_invalidate(arc);
}
static void btn_event_cb1(lv_event_t * e)
{
		if(!arc) return;
    /* 可选：获取事件代码 */
    lv_event_code_t code = lv_event_get_code(e);
    
    /* 可选：获取触发事件的对象 */
    lv_obj_t * btn = lv_event_get_target(e);
    
    /* 修改圆弧的样式 */
    lv_obj_set_style_arc_width(arc, 30, LV_PART_MAIN);
    lv_obj_set_style_arc_color(arc, lv_color_hex(0x00FF00), LV_PART_MAIN);
    
    /* 刷新显示 */
    lv_obj_invalidate(arc);
}
void ui_create_blue_button(void)
{
//    lv_obj_t *scr = lv_scr_act();          /* 当前屏幕 */
    /* 1) 创建按钮 */
    lv_obj_t * btn = lv_btn_create(scr);
    lv_obj_set_size(btn, 60, 30);          /* 宽高 */
    lv_obj_set_pos(btn, 260, 0);            /* 左上角坐标(x,y)，自己改 */
    lv_obj_add_event_cb(btn, btn_event_cb, LV_EVENT_CLICKED, NULL);
    /* 2) 设置按钮样式：蓝底 + 圆角 + 可选边框 */
    lv_obj_set_style_bg_color(btn, lv_color_hex(0x007BFF), 0); /* 蓝色 */
    lv_obj_set_style_bg_opa(btn, LV_OPA_COVER, 0);             /* 不透明 */
    lv_obj_set_style_radius(btn, 20, 0);                        /* 圆角 */
    /* 按下时变深一点（可选） */
    lv_obj_set_style_bg_color(btn, lv_color_hex(0x0056B3), LV_STATE_PRESSED);
    /* 3) 按钮文字 */
    lv_obj_t * label = lv_label_create(btn);
    lv_label_set_text(label, "ON");
    lv_obj_set_style_text_color(label, lv_color_white(), 0);
    lv_obj_center(label);   /* 让文字居中 */
	
	   /* 1) 创建按钮 */
    lv_obj_t * btn1 = lv_btn_create(scr);
    lv_obj_set_size(btn1, 60, 30);          /* 宽高 */
    lv_obj_set_pos(btn1, 260, 31);            /* 左上角坐标(x,y)，自己改 */
    lv_obj_add_event_cb(btn1, btn_event_cb1, LV_EVENT_CLICKED, NULL);
    /* 2) 设置按钮样式：蓝底 + 圆角 + 可选边框 */
    lv_obj_set_style_bg_color(btn1, lv_color_hex(0x007BFF), 0); /* 蓝色 */
    lv_obj_set_style_bg_opa(btn1, LV_OPA_COVER, 0);             /* 不透明 */
    lv_obj_set_style_radius(btn1, 20, 0);                        /* 圆角 */
    /* 按下时变深一点（可选） */
    lv_obj_set_style_bg_color(btn1, lv_color_hex(0x0056B3), LV_STATE_PRESSED);
    /* 3) 按钮文字 */
    lv_obj_t * label1 = lv_label_create(btn1);
    lv_label_set_text(label1, "OFF");
    lv_obj_set_style_text_color(label1, lv_color_white(), 0);
    lv_obj_center(label1);   /* 让文字居中 */
}
void ui_create_red_filled_circle(void)
{
//    lv_obj_t *scr = lv_scr_act();
    /* 圆的直径（像素） */
    const lv_coord_t d = 30;
    arc = lv_arc_create(scr);
    lv_obj_set_size(arc, d, d);
    lv_obj_set_pos(arc,100,50);
    /* 画整圆 */
    lv_arc_set_range(arc, 0, 360);
    lv_arc_set_value(arc, 0);
    lv_arc_set_bg_angles(arc, 0, 360);
    /* 隐藏指示器的小圆点 */
    lv_obj_remove_style(arc, NULL, LV_PART_KNOB);
    /* 让“弧线”变成“实心”：线宽 = 半径 */
    lv_obj_set_style_arc_width(arc, d, LV_PART_MAIN);
    lv_obj_set_style_arc_color(arc, lv_color_hex(0x00FF00), LV_PART_MAIN);
    /* 两端圆角，视觉更像实心圆 */
//    lv_obj_set_style_arc_rounded(arc, true, LV_PART_MAIN);
//    /* 不要背景/边框影响效果（可选） */
//    lv_obj_set_style_bg_opa(arc, LV_OPA_TRANSP, LV_PART_MAIN);
//    lv_obj_set_style_border_width(arc, 0, LV_PART_MAIN);
}
/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */
	HAL_DeInit();
  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_FSMC_Init();
  MX_USART1_UART_Init();
  MX_SPI1_Init();
  MX_TIM3_Init();
  /* USER CODE BEGIN 2 */
	lv_init();
	lv_port_disp_init();
	lv_port_indev_init();
//	lv_demo_widgets();
	scr = lv_scr_act();          /* 当前屏幕 */
	ui_create_blue_button();
	ui_create_red_filled_circle();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
		lv_task_handler();

//		if(touch_flag)
//		{
//			XPT2046_Read(&touch_x,&touch_y);
////			LCD_DrawPixel(touch_x,touch_y,COLOR_GREEN);	
//			LCD_DrawCircle(touch_x,touch_y,1,COLOR_GREEN);				
//		}
//		memset(LCD_Disbuf,0,256);
//		sprintf(LCD_Disbuf,"num:%6u",num);
//		LCD_Str(0,0,(const char*)LCD_Disbuf,COLOR_WHITE);
//		memset(LCD_Disbuf,0,256);
//		sprintf(LCD_Disbuf,"touch_y:%4u",touch_y);
//		LCD_Str(0,0+16,(const char*)LCD_Disbuf,COLOR_WHITE);		
//		HAL_Delay(20);
//		LCD_Clear(COLOR_BLUE);
//		HAL_Delay(100);
//		LCD_Clear(COLOR_GREEN);
//		HAL_Delay(100);
//		LCD_Clear(COLOR_RED);
//		HAL_Delay(100);		
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 25;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin == GPIO_PIN_10)
	{		
		if(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_10) == GPIO_PIN_RESET)
			touch_flag = 1;
		else
			touch_flag = 0;
	}
}
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim->Instance == TIM3)
	{
		lv_tick_inc(1); // 告诉LVGL：时间过了1ms
	}
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
