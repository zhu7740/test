/*    
      a×óbÓÒ
	  P1.0 -> PWMA
      P1.1 -> AIN2
      P1.2 -> AIN1
      P1.3 -> STBY
      P1.4 -> BIN1
      P1.5 -> BIN2
      P1.6 -> PWMB
      
      P2.4 -> ×î×ó   
	  P2.3 -> ×ó   
	  P2.2 -> ÖÐ   
	  P2.1 -> ÓÒ   
	  P2.0 -> ×îÓÒ	  
*/
#include <REGX52.H>
#include "sensor.h"
#include "timer0.h"
#include "LCD1602.h"


sbit PWMA = P1^0;
sbit AIN2 = P1^1;
sbit AIN1 = P1^2;
sbit STBY = P1^3;
sbit BIN1 = P1^4;
sbit BIN2 = P1^5;
sbit PWMB = P1^6;

unsigned char sensor_state;

void main(void)
{
	Timer0Init();
	LCD_Init();
	PWMA=1;
	AIN2=1;
	AIN1=0;
	STBY=1;
	BIN1=1;
	BIN2=0;
	PWMB=1;
    while(1)
	{
		STBY=1;
	    if (sensor_state==31){
			AIN1=0;
			AIN2=0;
			BIN1=1;
		    BIN2=0;
			
		}
		if (sensor_state==0){
			AIN1=1;
			AIN2=0;
			BIN1=0;
		    BIN2=0;
		}
		LCD_ShowNum(1,1,sensor_state,2);
	}
	
}

void Timer0_Routine() interrupt 1
{
	TL0 = 0x66;
	TH0 = 0xFC;	
	sensor_state=Sensor();
	
}
