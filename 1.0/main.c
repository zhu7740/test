/*    
      a左b右
	  P1.0 -> PWMA
      P1.1 -> AIN2
      P1.2 -> AIN1
      P1.3 -> STBY
      P1.4 -> BIN1
      P1.5 -> BIN2
      P1.6 -> PWMB
      
      P2.4 -> 最左   
	  P2.3 -> 左   
	  P2.2 -> 中   
	  P2.1 -> 右   
	  P2.0 -> 最右	  
*/
#include <REGX52.H>
#include "sensor.h"
#include "timer0.h"
#include "LCD1602.h"
#include "Delay.h"
#include "keyplus.h"
#include "ngine.h"

sbit PWMA = P1^0;
sbit STBY = P1^3;
sbit PWMB = P1^6;

unsigned char sensor_state;
unsigned char pwma=100,pwmb=100;

void main(void)
{
	Timer0Init();
	LCD_Init();
	STBY=1;//发动机使能引脚
	move_left();
	move_right();
    while(1)
	{
	    if (a[0]==1||a[0]==2){
			pwma++;
			a[0]=0;
		}
		if (a[1]==1||a[1]==2){
			pwma--;
			a[1]=0;
		}
		if (a[2]==1||a[2]==2){
			pwmb++;
			a[2]=0;
		}	
		if (a[3]==1||a[3]==2){
			pwmb--;
			a[3]=0;
		}
		LCD_ShowNum(1,1,sensor_state,2);
		LCD_ShowNum(1,4,a[0],1);
		LCD_ShowNum(1,5,a[1],1);
		LCD_ShowNum(1,6,a[2],1);
		LCD_ShowNum(1,7,a[3],1);
		LCD_ShowNum(2,1,pwma,3);
		LCD_ShowNum(2,5,pwmb,3);
	}
	
}

void Timer0_Routine() interrupt 1
{
	static unsigned char pwma_cnt,pwmb_cnt;
	TL0 = 0x66;
	TH0 = 0xFC;	
	sensor_state=Sensor();
	Keyplus();
	
	pwma_cnt=(pwma_cnt+1)%100;
	pwmb_cnt=(pwmb_cnt+1)%100;
	
	if (pwma_cnt<pwma){
	    PWMA=1;
	}
	else{
		PWMA=0;
	}
	if (pwmb_cnt<pwmb){
	    PWMB=1;
	}
	else{
		PWMB=0;
	}
}
