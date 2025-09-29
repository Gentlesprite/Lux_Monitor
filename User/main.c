#include "stm32f10x.h"
#include "Delay.h"
#include "ldr.h"
#include "adc.h"
#include "OLED_I2C.h"

u16 light;

void InitDisplay(void)
{
	  unsigned char i=0;
		for(i=0;i<4;i++)OLED_ShowCN(i*16,3,i+0,0);
	  OLED_ShowChar(64,3,':',2,0);
		Delay_ms(1000);
}

void displayLight(void) {
		light = LDR_LuxData();
    if (light > 999) light = 999;
    OLED_ShowChar(78, 3, (light % 1000) / 100 + '0', 2, 0);
    OLED_ShowChar(86, 3, (light % 100) / 10 + '0', 2, 0);
    OLED_ShowChar(94, 3, light % 10 + '0', 2, 0);
    OLED_ShowStr(102, 3, "Lux", 2, 0);
}


int main(void)
{
	DelayInit();
	I2C_Configuration();
	OLED_Init();
	LDR_Init();
	Adc_Init();
	OLED_CLS();
	InitDisplay();
	while (1)
	{
			displayLight();
		}
}
