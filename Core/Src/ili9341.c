#include "ili9341.h"

/* Send SPI byte */
static void spi_write(uint8_t data)
{
    HAL_SPI_Transmit(&hspi2, &data, 1, HAL_MAX_DELAY);
}

void ILI9341_WriteCommand(uint8_t cmd)
{
    DC_LOW();
    CS_LOW();
    spi_write(cmd);
    CS_HIGH();
}

void ILI9341_WriteData(uint8_t data)
{
    DC_HIGH();
    CS_LOW();
    spi_write(data);
    CS_HIGH();
}

void ILI9341_WriteDataBuffer(uint8_t *data, uint16_t len)
{
    DC_HIGH();
    CS_LOW();
    HAL_SPI_Transmit(&hspi2, data, len, HAL_MAX_DELAY);
    CS_HIGH();
}

void ILI9341_Reset(void)
{
    RST_LOW();
    HAL_Delay(20);
    RST_HIGH();
    HAL_Delay(150);
}

void ILI9341_Init(void)
{
    ILI9341_Reset();

    ILI9341_WriteCommand(0x01); // software reset
    HAL_Delay(100);

    ILI9341_WriteCommand(0x28); // display off

    ILI9341_WriteCommand(0x3A); // pixel format
    ILI9341_WriteData(0x55);    // 16-bit

    ILI9341_WriteCommand(0x36); // memory access control
    ILI9341_WriteData(0x48);    // rotation

    ILI9341_WriteCommand(0x11); // sleep out
    HAL_Delay(120);

    ILI9341_WriteCommand(0x29); // display on
}

void ILI9341_SetAddressWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
    ILI9341_WriteCommand(0x2A);
    ILI9341_WriteData(x0 >> 8);
    ILI9341_WriteData(x0 & 0xFF);
    ILI9341_WriteData(x1 >> 8);
    ILI9341_WriteData(x1 & 0xFF);

    ILI9341_WriteCommand(0x2B);
    ILI9341_WriteData(y0 >> 8);
    ILI9341_WriteData(y0 & 0xFF);
    ILI9341_WriteData(y1 >> 8);
    ILI9341_WriteData(y1 & 0xFF);

    ILI9341_WriteCommand(0x2C);
}

void ILI9341_DrawColor(uint16_t color)
{
    uint8_t data[2] = { color >> 8, color & 0xFF };

    ILI9341_SetAddressWindow(0, 0, ILI9341_WIDTH-1, ILI9341_HEIGHT-1);

    DC_HIGH();
    CS_LOW();

    for (uint32_t i = 0; i < ILI9341_WIDTH * ILI9341_HEIGHT; i++)
    {
        HAL_SPI_Transmit(&hspi2, data, 2, HAL_MAX_DELAY);
    }

    CS_HIGH();
}