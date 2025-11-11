#ifndef _SSD1963_FSMS_H_
#define _SSD1963_FSMS_H_

#ifdef __cplusplus
 extern "C" {
#endif

#include "stm32h7xx_hal.h"
#include "stm32h7xx_hal_gpio.h"
#include "stm32h7xx_hal_rcc.h"
#include "stm32h7xx_ll_fmc.h"
#include "fmc.h"
#include "dma.h"

#include <stdlib.h>
#include <string.h>
//#include <tft.h>

#define USE_DMA 1

#define BIT_WIDTH_16
#define FSMC_Ax               16              // use A16 as RS
#define FSMC_NEx              1               // use subbank 1

#define FSMC_ADDRESS  (0xC0000000 + ((FSMC_NEx-1) << 26))
#define LCD_CMD_ADDR  (FSMC_ADDRESS)

#ifdef BIT_WIDTH_16
#define LCD_DATA_ADDR (FSMC_ADDRESS | 1 << (FSMC_Ax + 1))
#define CMD       (*((volatile uint16_t*) LCD_CMD_ADDR))
#define DAT      (*((volatile uint16_t*) LCD_DATA_ADDR))
#else
#define LCD_DATA_ADDR (FSMC_ADDRESS | 1 << (FSMC_Ax + 0))
#define CMD       (*((volatile uint8_t*) LCD_CMD_ADDR))
#define DAT      (*((volatile uint8_t*) LCD_DATA_ADDR))
#endif

#define FMC_BANK1_REG  ((uint16_t *) 0xC0000000)  // Register Address for A0
#define FMC_BANK1_DATA ((uint16_t *) 0xC0020000)  // Data Address for A16

#define MIRROR_V 0
#define MIRROR_H 0

#define LCD_RST_SET   HAL_GPIO_WritePin(GPIOC, GPIO_PIN_6, GPIO_PIN_SET);
#define LCD_RST_RESET HAL_GPIO_WritePin(GPIOC, GPIO_PIN_6, GPIO_PIN_RESET);

#define LSHIFT 0

#define LCD_HEIGHT      800
#define LCD_WIDTH       480

#define BLACK 	0x000000 /*   0,   0,   0 */
#define WHITE 	0xFFFFFF /* 255, 255, 255 */
#define RED 		0xFF0000 /* 255,   0,   0 */
#define BLUE 		0x0000FF /*   0,   0, 255 */
#define BLUE_D 	0x0000A0 /*   0,   0, 160 */
#define CYAN 		0x00FFFF /*   0, 255, 255 */
#define CYAN_D	0x008080 /*   0, 128, 128 */
#define YELLOW 	0xFFFF00 /* 255, 255,   0 */
#define MAGENTA 0xFF00FF /* 255,   0, 255 */
#define GREEN 	0x00FF00 /*   0, 255,   0 */
#define GREEN_D 0x008000 /*   0, 128,   0 */
#define PURPLE 	0x800080 /* 128,   0, 128 */
#define TEAL 		0x008080
#define NAVY 		0x000080 /*   0,   0, 128 */
#define SILVER 	0xC0C0C0 /* 192, 192, 192 */
#define GRAY 		0x808080 /* 128, 128, 128 */
#define ORANGE 	0xFFA500 /* 255, 165,   0 */
#define BROWN 	0xA52A2A
#define MAROON 	0x800000 /* 128,   0,   0 */
#define OLIVE 	0x808000 /* 128, 128,   0 */
#define LIME 		0xBFFF00 /* 191, 255,   0 */

#define COLOR_BLACK     0x0000
#define COLOR_WHITE     0xFFFF
#define COLOR_RED       0xF800
#define COLOR_GREEN     0x07E0
#define COLOR_BLUE      0x001F
#define COLOR_YELLOW    0xFFE0
#define COLOR_MAGENTA   0xF81F
#define COLOR_CYAN      0x07FF
#define COLOR_GRAY      0x8410

#define MAX_BYTES_TO_SEND	(65000)

enum {
	BITMAP_IDLE,
	BITMAP_SENDING
};

typedef struct { // Data stored PER GLYPH
	uint16_t bitmapOffset;     // Pointer into GFXfont->bitmap
	uint8_t  width, height;    // Bitmap dimensions in pixels
	uint8_t  xAdvance;         // Distance to advance cursor (x axis)
	int8_t   xOffset, yOffset; // Dist from cursor position to UL corner
} GFXglyph;

typedef struct { // Data stored for FONT AS A WHOLE:
	uint8_t  *bitmap;      // Glyph bitmaps, concatenated
	GFXglyph *glyph;       // Glyph array
	uint8_t   first, last; // ASCII extents
	uint8_t   yAdvance;    // Newline distance (y axis)
} GFXfont;

typedef struct {
	uint16_t * pData;
	uint32_t ulSize;
	uint32_t ulCurrentIndex;
	uint32_t ulSizeToSend;
	uint8_t ubStatus;
} BIT_MAP_INFOR;

uint16_t RGB(uint8_t r, uint8_t g, uint8_t b);

void LCD_Init(void);
void LCD_Bright(uint8_t bright);

void LCD_Pixel(uint16_t x, uint16_t y, uint32_t color24);
void LCD_Rect_Fill(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint32_t color24);
void LCD_Line(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint8_t size, uint32_t color24);
void LCD_Rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint8_t size, uint32_t color24);
void LCD_Triangle(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t x3, uint16_t y3, uint8_t size, uint32_t color24);
void LCD_Ellipse(int16_t x0, int16_t y0, int16_t rx, int16_t ry, uint8_t fill, uint8_t size, uint32_t color24);
void LCD_Circle(uint16_t x, uint16_t y, uint8_t radius, uint8_t fill, uint8_t size, uint32_t color24);
void LCD_Rect_Round(uint16_t x, uint16_t y, uint16_t length, uint16_t width, uint16_t r, uint8_t size, uint32_t color24);
void LCD_Rect_Round_Fill(uint16_t x, uint16_t y, uint16_t length, uint16_t width, uint16_t r, uint32_t color24);
void LCD_Font(uint16_t x, uint16_t y, char *text, const GFXfont *p_font, uint8_t size, uint32_t color24);

void TFT_Set_X(uint16_t start_x,uint16_t end_x);
void TFT_Set_Y(uint16_t start_y,uint16_t end_y);
void TFT_Set_Work_Area(uint16_t x, uint16_t y, uint16_t length, uint16_t width);
void TFT_Clear_Screen(uint16_t color);
void LcdTransferComplete(DMA_HandleTypeDef *_hdma);
void TFT_Fill_Screen(int32_t act_x1, int32_t act_y1, uint16_t width, uint16_t height, uint16_t color);
void Dev_Ssd1963_WriteData(uint16_t * pData, uint32_t ulLen);
void LCD_Window(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2);
void LCD_Send_Cmd(uint16_t cmd);
void LCD_Send_Dat(uint16_t dat);
void Dev_Ssd1963_SetRectangularArea(int32_t act_x1, int32_t act_y1, int32_t act_x2, int32_t act_y2);
void TFT_Write_Bitmap(uint32_t act_x1, uint32_t act_y1, uint32_t width, uint32_t height, uint16_t * bitmap);

void Ssd1963_Init(void);
void Ssd1963_SetActiveWindow(uint16_t act_x1, uint16_t act_y1, uint16_t act_x2, uint16_t act_y2);
void Ssd1963_FillRectangular(uint16_t act_x1, uint16_t act_y1, uint16_t act_x2, uint16_t act_y2, uint16_t uwColor);
void Ssd1963_ClearScreen(uint16_t uwColor);
void Ssd1963_DrawBitmap(uint16_t act_x1, uint16_t act_y1, uint16_t width, uint16_t height, uint16_t * bitmap);

#define LCD_RESET			 		  0x0001
#define LCD_SLEEP_OUT		  	0x0011
#define LCD_GAMMA			    	0x0026
#define LCD_DISPLAY_OFF			0x0028
#define LCD_DISPLAY_ON			0x0029
#define LCD_COLUMN_ADDR			0x002A
#define LCD_PAGE_ADDR			  0x002B
#define LCD_GRAM				    0x002C
#define LCD_MAC			        0x0036
#define LCD_PIXEL_FORMAT    0x003A
#define LCD_WDB			    	  0x0051
#define LCD_WCD				      0x0053
#define LCD_RGB_INTERFACE   0x00B0
#define LCD_FRC					    0x00B1
#define LCD_BPC					    0x00B5
#define LCD_DFC				 	    0x00B6
#define LCD_POWER1					0x00C0
#define LCD_POWER2					0x00C1
#define LCD_VCOM1						0x00C5
#define LCD_VCOM2						0x00C7
#define LCD_POWERA					0x00CB
#define LCD_POWERB					0x00CF
#define LCD_PGAMMA					0x00E0
#define LCD_NGAMMA					0x00E1
#define LCD_DTCA						0x00E8
#define LCD_DTCB						0x00EA
#define LCD_POWER_SEQ				0x00ED
#define LCD_3GAMMA_EN				0x00F2
#define LCD_INTERFACE				0x00F6
#define LCD_PRC				   	  0x00F7
#define LCD_VERTICAL_SCROLL 0x0033

#ifdef __cplusplus
}
#endif

#endif /* _SSD1963_FSMS_H_ */
