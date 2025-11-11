#include "ssd1963_fsmc.h"

#define LCD_WIDTH_PIXEL			(800)
#define LCD_HEIGHT_PIXEL		(480)
#define LCD_BUFFER_WIDTH_RATIO	(8)
#define LCD_BUFFER_SIZE			((LCD_WIDTH_PIXEL/LCD_BUFFER_WIDTH_RATIO)*LCD_HEIGHT_PIXEL)

volatile uint8_t ubTransferComplateFlag = 0;
uint16_t g_aulLcdBuffer[LCD_BUFFER_SIZE];
BIT_MAP_INFOR MyBitMap;

#define SSD1963_DELAY_MS(delay)	HAL_Delay(delay)

void Dev_Ssd1963_WriteData(uint16_t * pData, uint32_t ulLen)
{
	HAL_DMA_Start_IT(&hdma_memtomem_dma1_stream0, (uint32_t)pData, (0xC0020000), ulLen);
}

void LcdTransferComplete(DMA_HandleTypeDef *_hdma)
{
	ubTransferComplateFlag=1;
//	DMA_TransferComplete();
}

void _Ssd1963_WriteCommand(uint16_t uwCmd)
{
	*FMC_BANK1_REG = uwCmd;
}

void _Ssd1963_WriteDataSingle(uint16_t uwData)
{
	*FMC_BANK1_DATA = uwData;
}

void _Ssd1963WriteDataDMA(uint16_t * pData, uint32_t ulLen)
{
	HAL_DMA_Start_IT(&hdma_memtomem_dma1_stream0, (uint32_t)pData, (0xC0020000), ulLen);
}

void _Ssd1963_DmaTransferComplete(DMA_HandleTypeDef *_hdma)
{
	ubTransferComplateFlag = 1;
	//
	MyBitMap.ulCurrentIndex += MyBitMap.ulSizeToSend;
	if(MyBitMap.ulCurrentIndex >= MyBitMap.ulSize)
	{
		MyBitMap.ubStatus = BITMAP_IDLE;
		return;
	}
	if((MyBitMap.ulSize - MyBitMap.ulCurrentIndex) > MAX_BYTES_TO_SEND)
	{
		MyBitMap.ulSizeToSend = MAX_BYTES_TO_SEND;
	}
	else
	{
		MyBitMap.ulSizeToSend = (MyBitMap.ulSize - MyBitMap.ulCurrentIndex);
	}
	_Ssd1963WriteDataDMA(&MyBitMap.pData[MyBitMap.ulCurrentIndex], MyBitMap.ulSizeToSend);
}

void Ssd1963_Init(void)
{
	HAL_GPIO_WritePin(LCD_RESET_GPIO_Port, LCD_RESET_Pin, GPIO_PIN_RESET);
	SSD1963_DELAY_MS(20);
	HAL_GPIO_WritePin(LCD_RESET_GPIO_Port, LCD_RESET_Pin, GPIO_PIN_SET);
	SSD1963_DELAY_MS(20);

	_Ssd1963_WriteCommand(0xE2);		//PLL multiplier, set PLL clock to 120M
	_Ssd1963_WriteDataSingle(0x23);	    //N=0x36 for 6.5M, 0x23 for 10M crystal
	_Ssd1963_WriteDataSingle(0x02);
	_Ssd1963_WriteDataSingle(0x04);
	_Ssd1963_WriteCommand(0xE0);		// PLL enable
	_Ssd1963_WriteDataSingle(0x01);
	SSD1963_DELAY_MS(10);
	_Ssd1963_WriteCommand(0xE0);
	_Ssd1963_WriteDataSingle(0x03);
	SSD1963_DELAY_MS(10);
	_Ssd1963_WriteCommand(0x01);		// software reset
	SSD1963_DELAY_MS(100);
	_Ssd1963_WriteCommand(0xE6);		//PLL setting for PCLK, depends on resolution
	_Ssd1963_WriteDataSingle(0x04);
	_Ssd1963_WriteDataSingle(0x93);
	_Ssd1963_WriteDataSingle(0xE0);

	_Ssd1963_WriteCommand(0xB0);		//LCD SPECIFICATION
	_Ssd1963_WriteDataSingle(0x00);		// 0x24
	_Ssd1963_WriteDataSingle(0x00);
	_Ssd1963_WriteDataSingle(0x03);		//Set HDP	799
	_Ssd1963_WriteDataSingle(0x1F);
	_Ssd1963_WriteDataSingle(0x01);		//Set VDP	479
	_Ssd1963_WriteDataSingle(0xDF);
	_Ssd1963_WriteDataSingle(0x00);

	_Ssd1963_WriteCommand(0xB4);		//HSYNC
	_Ssd1963_WriteDataSingle(0x03);		//Set HT	928
	_Ssd1963_WriteDataSingle(0xA0);
	_Ssd1963_WriteDataSingle(0x00);		//Set HPS	46
	_Ssd1963_WriteDataSingle(0x2E);
	_Ssd1963_WriteDataSingle(0x30);		//Set HPW	48
	_Ssd1963_WriteDataSingle(0x00);		//Set LPS	15
	_Ssd1963_WriteDataSingle(0x0F);
	_Ssd1963_WriteDataSingle(0x00);

	_Ssd1963_WriteCommand(0xB6);		//VSYNC
	_Ssd1963_WriteDataSingle(0x02);		//Set VT	525
	_Ssd1963_WriteDataSingle(0x0D);
	_Ssd1963_WriteDataSingle(0x00);		//Set VPS	16
	_Ssd1963_WriteDataSingle(0x10);
	_Ssd1963_WriteDataSingle(0x10);		//Set VPW	16
	_Ssd1963_WriteDataSingle(0x00);		//Set FPS	8
	_Ssd1963_WriteDataSingle(0x08);

	_Ssd1963_WriteCommand(0xBA);
	_Ssd1963_WriteDataSingle(0x05);		//GPIO[3:0] out 1

	_Ssd1963_WriteCommand(0xB8);
	_Ssd1963_WriteDataSingle(0x07);	    //GPIO3=input, GPIO[2:0]=output
	_Ssd1963_WriteDataSingle(0x01);		//GPIO0 normal

	//_Ssd1963_WriteCommand(0x36);		//rotation
	//_Ssd1963_WriteDataSingle(0x21);		// -- Set to 0x22 to rotate 180 degrees 0x21

	_Ssd1963_WriteCommand(0xba);		//rotation
	_Ssd1963_WriteDataSingle(0x01);		// -- Set to 0x22 to rotate 180 degrees 0x21


	_Ssd1963_WriteCommand(0xF0);		//pixel data interface
	_Ssd1963_WriteDataSingle(0x03);


	SSD1963_DELAY_MS(10);

	Ssd1963_SetActiveWindow(0, 0, 799, 479);
	_Ssd1963_WriteCommand(0x29);		//display on

	_Ssd1963_WriteCommand(0xBE);		//set PWM for B/L
	_Ssd1963_WriteDataSingle(0x06);
	_Ssd1963_WriteDataSingle(0xF0);
	_Ssd1963_WriteDataSingle(0x01);
	_Ssd1963_WriteDataSingle(0xF0);
	_Ssd1963_WriteDataSingle(0x00);
	_Ssd1963_WriteDataSingle(0x00);

	_Ssd1963_WriteCommand(0xD0);
	_Ssd1963_WriteDataSingle(0x0D);

	_Ssd1963_WriteCommand(0x2C);

	HAL_DMA_RegisterCallback(&hdma_memtomem_dma1_stream0, HAL_DMA_XFER_CPLT_CB_ID, _Ssd1963_DmaTransferComplete);
}

void Ssd1963_SetActiveWindow(uint16_t act_x1, uint16_t act_y1, uint16_t act_x2, uint16_t act_y2)
{
	_Ssd1963_WriteCommand(0x002A);
	_Ssd1963_WriteDataSingle(act_x1 >> 8);
	_Ssd1963_WriteDataSingle(0x00FF & act_x1);
	_Ssd1963_WriteDataSingle(act_x2 >> 8);
	_Ssd1963_WriteDataSingle(0x00FF & act_x2);

	_Ssd1963_WriteCommand(0x002B);
	_Ssd1963_WriteDataSingle(act_y1 >> 8);
	_Ssd1963_WriteDataSingle(0x00FF & act_y1);
	_Ssd1963_WriteDataSingle(act_y2 >> 8);
	_Ssd1963_WriteDataSingle(0x00FF & act_y2);

	_Ssd1963_WriteCommand(0x002c);
}

void Ssd1963_FillRectangular(uint16_t act_x1, uint16_t act_y1, uint16_t act_x2, uint16_t act_y2, uint16_t uwColor)
{
	Ssd1963_SetActiveWindow(act_x1, act_y1, act_x2, act_y2);

	uint32_t ulRemainByte = (act_x2-act_x1)*(act_y2-act_y1);
	uint32_t ulSendByte = 0;

	for(uint32_t i = 0 ; i < LCD_BUFFER_SIZE ; i++)
	{
		g_aulLcdBuffer[i] = uwColor;
	}

	if(ulRemainByte > LCD_BUFFER_SIZE)
	{
		while(ulRemainByte)
		{
			if(ulRemainByte > LCD_BUFFER_SIZE)
			{
				ulSendByte = LCD_BUFFER_SIZE;
			}
			else
			{
				ulSendByte = ulRemainByte;
			}
			_Ssd1963WriteDataDMA(g_aulLcdBuffer, ulSendByte);
			while(ubTransferComplateFlag==0);
			ubTransferComplateFlag=0;
			ulRemainByte -= ulSendByte;
		}
	}
	else
	{
		_Ssd1963WriteDataDMA(g_aulLcdBuffer, ulRemainByte);
		while(ubTransferComplateFlag==0);
		ubTransferComplateFlag=0;
	}
}

void Ssd1963_ClearScreen(uint16_t uwColor)
{
	Ssd1963_SetActiveWindow(0, 0, 800, 480);
	for(uint32_t i = 0 ; i < LCD_BUFFER_SIZE ; i++)
	{
		g_aulLcdBuffer[i] = uwColor;
	}
	for(uint32_t i = 0 ; i < LCD_BUFFER_WIDTH_RATIO ; i++)
	{
		_Ssd1963WriteDataDMA(g_aulLcdBuffer, LCD_BUFFER_SIZE);
		while(ubTransferComplateFlag==0);
		ubTransferComplateFlag=0;
	}
}

void Ssd1963_DrawBitmap(uint16_t act_x1, uint16_t act_y1, uint16_t width, uint16_t height, uint16_t * bitmap)
{
	if(MyBitMap.ubStatus == BITMAP_SENDING)
	{
		return;
	}

	Ssd1963_SetActiveWindow(act_x1, act_y1, act_x1+width-1, act_y1+height-1);

	MyBitMap.pData = bitmap;
	MyBitMap.ulSize = width * height * 2;
	MyBitMap.ulCurrentIndex = 0;
	MyBitMap.ubStatus = BITMAP_SENDING;
	if(MyBitMap.ulSize > MAX_BYTES_TO_SEND)
	{
		MyBitMap.ulSizeToSend = MAX_BYTES_TO_SEND;
	}
	else
	{
		MyBitMap.ulSizeToSend = MyBitMap.ulSize;
	}

	_Ssd1963WriteDataDMA(&MyBitMap.pData[MyBitMap.ulCurrentIndex], MyBitMap.ulSizeToSend);
}

