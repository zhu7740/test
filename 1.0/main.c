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
	  P2.2 -> ÖĞ   
	  P2.1 -> ÓÒ   
	  P2.0 -> ×îÓÒ	  
*/
#include <REGX52.H>
#include "sensor.h"
#include "timer0.h"
#include "LCD1602.h"
#include "Delay.h"
#include "keyplus.h"
#include "engine.h"

sbit PWMA = P1^0;
sbit STBY = P1^3;
sbit PWMB = P1^6;

unsigned char sensor_state;
unsigned char pwma=100,pwmb=100;

void main(void)
{
	Timer0Init();
	Timer1Init();
	LCD_Init();//É¾
	STBY=1;//·¢¶¯»úÊ¹ÄÜÒı½Å
	move_left();
	move_right();
    while(1)
	{
	    if (a[0]==1||a[0]==2){//É¾
			pwma++;//É¾
			a[0]=0;//É¾
		}//É¾
		if (a[1]==1||a[1]==2){//É¾
			pwma--;//É¾
			a[1]=0;//É¾
		}//É¾
		if (a[2]==1||a[2]==2){//É¾
			pwmb++;//É¾
			a[2]=0;//É¾
		}	//É¾
		if (a[3]==1||a[3]==2){//É¾
			pwmb--;//É¾
			a[3]=0;//É¾
		}//É¾
		LCD_ShowNum(1,1,sensor_state,2);//É¾
		LCD_ShowNum(1,4,a[0],1);//É¾
		LCD_ShowNum(1,5,a[1],1);//É¾
		LCD_ShowNum(1,6,a[2],1);//É¾
		LCD_ShowNum(1,7,a[3],1);//É¾
		LCD_ShowNum(2,1,pwma,3);//É¾
		LCD_ShowNum(2,5,pwmb,3);//É¾
	}
	
}

void Timer0_Routine() interrupt 1
{
	TL0 = 0x66;
	TH0 = 0xFC;	
	sensor_state=Sensor();
	Keyplus();//É¾
}

void Timer1_Routine(void) interrupt 3 using 1
{
    static unsigned char pwma_cnt,pwmb_cnt;
	pwma_cnt+=pwma;
	if(pwma_cnt>=100){
	    pwma_cnt-=100;
		PWMA=1;
	}
	else{
	    PWMA=0;
	}
	pwmb_cnt+=pwmb;
	if(pwmb_cnt>=100){
	    pwmb_cnt-=100;
		PWMB=1;
	}
	else{
	    PWMB=0;
	}
}
