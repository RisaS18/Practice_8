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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "ili9341.h"
#include "stm32f4xx_hal_gpio.h"
#include "xpt2046.h"
#include "lvgl.h"
#include "src/core/lv_disp.h"
#include "src/core/lv_obj_pos.h"
#include "src/core/lv_obj_style.h"
#include "src/misc/lv_color.h"
#include "src/widgets/lv_label.h"
#include <stdint.h>
#include <stdio.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

// Practicing Git

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
SPI_HandleTypeDef hspi2;

UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
static lv_disp_draw_buf_t draw_buf;

static lv_color_t buf1[240 * 20];
static lv_color_t buf2[240 * 20];

static lv_disp_drv_t disp_drv;
static lv_indev_drv_t indev_drv;

lv_obj_t *scr_menu;
lv_obj_t *scr_touch;
lv_obj_t *scr_calc;
static lv_obj_t *menu_btn1;

//static lv_color_t cbuf[LV_CANVAS_BUF_SIZE_TRUE_COLOR(TRI_W, TRI_H)];

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI2_Init(void);
static void MX_USART2_UART_Init(void);

/* USER CODE BEGIN PFP */
static void Menu_Setup(void);
static void Color_Demo_Setup(void);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void my_flush_cb(lv_disp_drv_t *drv,
                 const lv_area_t *area,
                 lv_color_t *color_p)
{
    uint16_t width  = area->x2 - area->x1 + 1;
    uint16_t height = area->y2 - area->y1 + 1;

    ILI9341_SetAddressWindow(
        area->x1,
        area->y1,
        area->x2,
        area->y2
    );

    DC_HIGH();
    CS_LOW();

    HAL_SPI_Transmit(
        &hspi2,
        (uint8_t *)color_p,
        width * height * 2,
        HAL_MAX_DELAY
    );

    CS_HIGH();

    lv_disp_flush_ready(drv);
}

void my_touchpad_read(lv_indev_drv_t *drv, lv_indev_data_t *data)
{
    uint16_t raw_x, raw_y;
    static lv_point_t last_point;

    if(XPT2046_Read(&raw_x, &raw_y))
    {
        data->state = LV_INDEV_STATE_PRESSED;

        data->point.x =
            (raw_x - 600) * 240 / (3400 - 600);

        data->point.y =
            (3500 - raw_y) * 320 / (3500 - 600);

        if(data->point.x > 239)
            data->point.x = 239;

        if(data->point.y > 319)
            data->point.y = 319;

        char buf[50];

        sprintf(buf, "LVGL X=%d Y=%d\r\n", data->point.x, data->point.y);

        HAL_UART_Transmit(&huart2, (uint8_t *)buf, strlen(buf), 100);
    }
    else
    {
        data->state = LV_INDEV_STATE_RELEASED;
        data->point = last_point;
    }
}

void go_touch(lv_event_t *e)
{
  lv_scr_load(scr_touch);
}

void go_menu(lv_event_t *e)
{
    lv_scr_load(scr_menu);
}

void red_button_event(lv_event_t *e)
{
    lv_obj_set_style_bg_color(lv_scr_act(), lv_color_hex(0xFF0000), 0);
    HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_SET);
}


void green_button_event(lv_event_t *e)
{
    lv_obj_set_style_bg_color(lv_scr_act(), lv_color_hex(0x00FF00), 0);
    HAL_GPIO_TogglePin(LD2_GPIO_Port, LD2_Pin);
}

void Menu_Setup(void){
  menu_btn1 = lv_btn_create(scr_menu);

  lv_obj_set_size(menu_btn1, 200, 60);

  lv_obj_align(menu_btn1, LV_ALIGN_TOP_MID, 0, 60);

  lv_obj_t *label1 = lv_label_create(menu_btn1);
  lv_label_set_text(label1, "Color Demo");
  lv_obj_center(label1);

  lv_obj_add_event_cb(menu_btn1, go_touch, LV_EVENT_PRESSED, NULL);
}

void Color_Demo_Setup(void){
  lv_obj_t *touch_btn1 = lv_btn_create(scr_touch);
  lv_obj_set_style_radius(touch_btn1, 15, 0);
  lv_obj_t *label_1 = lv_label_create(touch_btn1);
  lv_obj_t *touch_btn2 = lv_btn_create(scr_touch);
  lv_obj_set_style_radius(touch_btn2, 15, 0);
  lv_obj_t *label_2 = lv_label_create(touch_btn2);

  lv_obj_set_style_bg_color(scr_touch, lv_color_hex(0x000000), 0);
  lv_obj_set_style_bg_opa(scr_touch, LV_OPA_COVER, 0);

  /* REMOVE THEME COMPLETELY */
  lv_obj_remove_style_all(touch_btn1);
  lv_obj_remove_style_all(touch_btn2);

  /* BUTTON SIZE + POSITION */
  lv_obj_set_size(touch_btn1, 120, 60);
  lv_obj_set_pos(touch_btn1, 60, 50);
  lv_obj_set_size(touch_btn2, 120, 60);
  lv_obj_set_pos(touch_btn2, 60, 150);

  /* BUTTON STYLE */
  lv_obj_set_style_bg_color(touch_btn1, lv_color_hex(0xFF0000), 0);
  lv_obj_set_style_bg_opa(touch_btn1, LV_OPA_COVER, 0);
  lv_obj_set_style_radius(touch_btn1, 10, 0);

  lv_obj_set_style_bg_color(touch_btn2, lv_color_hex(0x00FF00), 0);
  lv_obj_set_style_bg_opa(touch_btn2, LV_OPA_COVER, 0);
  lv_obj_set_style_radius(touch_btn2, 10, 0);

  /* LABEL */
  lv_label_set_text(label_1, "RED");
  lv_obj_set_style_text_color(label_1, lv_color_hex(0xFFFFFF), 0);
  lv_obj_center(label_1);

  lv_label_set_text(label_2, "GREEN");
  lv_obj_set_style_text_color(label_2, lv_color_hex(0xFFFFFF), 0);
  lv_obj_center(label_2);

  /* Event Callback*/
  lv_obj_add_event_cb(touch_btn1, red_button_event, LV_EVENT_PRESSED, NULL);
  lv_obj_add_event_cb(touch_btn2, green_button_event, LV_EVENT_PRESSED, NULL);

}


/* USER CODE END 0 */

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

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_SPI2_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */
  ILI9341_Init();

  XPT2046_Init();
  //ILI9341_DrawColor(0xF800); // red screen
  lv_init();

  lv_disp_draw_buf_init(&draw_buf, buf1, buf2, 240 * 20);

  lv_disp_drv_init(&disp_drv);

  disp_drv.hor_res = 240;
  disp_drv.ver_res = 320;

  disp_drv.flush_cb = my_flush_cb;

  disp_drv.draw_buf = &draw_buf;

  lv_disp_drv_register(&disp_drv);

  lv_indev_drv_init(&indev_drv);
  indev_drv.type = LV_INDEV_TYPE_POINTER;
  indev_drv.read_cb = my_touchpad_read;
  lv_indev_drv_register(&indev_drv);
  
  scr_menu = lv_obj_create(NULL);
  scr_touch = lv_obj_create(NULL);
  scr_calc = lv_obj_create(NULL);

  Menu_Setup();
  Color_Demo_Setup();

  lv_scr_load(scr_menu);
  printf("Testing branch\n");


  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
    /* USER CODE BEGIN 3 */
    lv_timer_handler();
    lv_tick_inc(5);
    HAL_Delay(5);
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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 16;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief SPI2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI2_Init(void)
{

  /* USER CODE BEGIN SPI2_Init 0 */

  /* USER CODE END SPI2_Init 0 */

  /* USER CODE BEGIN SPI2_Init 1 */

  /* USER CODE END SPI2_Init 1 */
  /* SPI2 parameter configuration*/
  hspi2.Instance = SPI2;
  hspi2.Init.Mode = SPI_MODE_MASTER;
  hspi2.Init.Direction = SPI_DIRECTION_2LINES;
  hspi2.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi2.Init.CLKPolarity = SPI_POLARITY_LOW;
  hspi2.Init.CLKPhase = SPI_PHASE_1EDGE;
  hspi2.Init.NSS = SPI_NSS_SOFT;
  hspi2.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_32;
  hspi2.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi2.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi2.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi2.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI2_Init 2 */

  /* USER CODE END SPI2_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, CS_Pin|RESET_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, LD2_Pin|T_CS_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(DC_GPIO_Port, DC_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : CS_Pin RESET_Pin */
  GPIO_InitStruct.Pin = CS_Pin|RESET_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : LD2_Pin T_CS_Pin */
  GPIO_InitStruct.Pin = LD2_Pin|T_CS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : DC_Pin */
  GPIO_InitStruct.Pin = DC_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(DC_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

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
#ifdef USE_FULL_ASSERT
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
