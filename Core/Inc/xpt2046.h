#ifndef XPT2046_H
#define XPT2046_H

#include "stm32f4xx_hal.h"
#include <stdint.h>
#include <stdbool.h>

/* SPI handle from main */
extern SPI_HandleTypeDef hspi2;

/* GPIO definitions (from CubeMX) */
#define XPT2046_CS_PORT   GPIOA
#define XPT2046_CS_PIN    GPIO_PIN_6

#define XPT2046_IRQ_PORT  GPIOA
#define XPT2046_IRQ_PIN   GPIO_PIN_7

/* Public API */
void XPT2046_Init(void);
bool XPT2046_Touched(void);
uint8_t XPT2046_Read(uint16_t *x, uint16_t *y);

#endif