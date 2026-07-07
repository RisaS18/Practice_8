#ifndef __ILI9341_H__
#define __ILI9341_H__

#include "stm32f4xx_hal.h"
#include <stdint.h>

/* SPI handle (defined in main.c) */
extern SPI_HandleTypeDef hspi2;

/* Screen size */
#define ILI9341_WIDTH   240
#define ILI9341_HEIGHT  320

/* GPIO control pins */
#define TFT_CS_PORT   GPIOC
#define TFT_CS_PIN    GPIO_PIN_0

#define TFT_DC_PORT   GPIOB
#define TFT_DC_PIN    GPIO_PIN_0

#define TFT_RST_PORT  GPIOC
#define TFT_RST_PIN   GPIO_PIN_1

/* Control macros */
#define CS_LOW()   HAL_GPIO_WritePin(TFT_CS_PORT, TFT_CS_PIN, GPIO_PIN_RESET)
#define CS_HIGH()  HAL_GPIO_WritePin(TFT_CS_PORT, TFT_CS_PIN, GPIO_PIN_SET)

#define DC_LOW()   HAL_GPIO_WritePin(TFT_DC_PORT, TFT_DC_PIN, GPIO_PIN_RESET)
#define DC_HIGH()  HAL_GPIO_WritePin(TFT_DC_PORT, TFT_DC_PIN, GPIO_PIN_SET)

#define RST_LOW()  HAL_GPIO_WritePin(TFT_RST_PORT, TFT_RST_PIN, GPIO_PIN_RESET)
#define RST_HIGH() HAL_GPIO_WritePin(TFT_RST_PORT, TFT_RST_PIN, GPIO_PIN_SET)

/* Functions */
void ILI9341_Init(void);
void ILI9341_Reset(void);
void ILI9341_WriteCommand(uint8_t cmd);
void ILI9341_WriteData(uint8_t data);
void ILI9341_WriteDataBuffer(uint8_t *data, uint16_t len);

void ILI9341_SetAddressWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
void ILI9341_DrawColor(uint16_t color);

#endif