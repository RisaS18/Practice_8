#include "xpt2046.h"
#include "ili9341.h"
/* ===== low level control ===== */

static void XPT_CS_LOW(void)
{
    HAL_GPIO_WritePin(XPT2046_CS_PORT, XPT2046_CS_PIN, GPIO_PIN_RESET);
}

static void XPT_CS_HIGH(void)
{
    HAL_GPIO_WritePin(XPT2046_CS_PORT, XPT2046_CS_PIN, GPIO_PIN_SET);
}

/* SPI transfer */
static uint8_t XPT2046_SPI(uint8_t data)
{
    uint8_t rx = 0;
    HAL_SPI_TransmitReceive(&hspi2, &data, &rx, 1, HAL_MAX_DELAY);
    return rx;
}

/* ===== init ===== */

void XPT2046_Init(void)
{
    XPT_CS_HIGH();
}

/* ===== touch detect ===== */

// bool XPT2046_Touched(void)
// {
//     return (HAL_GPIO_ReadPin(XPT2046_IRQ_PORT, XPT2046_IRQ_PIN) == GPIO_PIN_RESET);
// }

/* ===== read raw ADC ===== */

static uint16_t XPT2046_ReadChannel(uint8_t cmd)
{
    uint8_t high, low;
    uint16_t value;

    CS_HIGH();
    XPT_CS_LOW();

    XPT2046_SPI(cmd);

    /* throw away one byte */
    //XPT2046_SPI(0x00);

    high = XPT2046_SPI(0x00);
    low  = XPT2046_SPI(0x00);

    XPT_CS_HIGH();

    value = ((high << 8) | low) >> 3;  // 12-bit result

    return value;
}

/* ===== public read ===== */

uint8_t XPT2046_Read(uint16_t *x, uint16_t *y)
{
    // if(!(XPT2046_Touched())){
    //     return 0;
    // }

    /* XPT2046 commands */
    *x = XPT2046_ReadChannel(0xD0); // X position
    *y = XPT2046_ReadChannel(0x90); // Y position

    if((*x < 100) && (*y > 4000)){
        return 0;
    }

    return 1;
}