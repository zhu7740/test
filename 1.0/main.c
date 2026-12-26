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
#include "engine.h"
#include "Key.h"

sbit PWMA = P1^0;
sbit STBY = P1^3;
sbit PWMB = P1^6;

unsigned char sensor_state;
unsigned char mode;
unsigned char pwma=100,pwmb=100;
unsigned char log; 
unsigned char key_state;
unsigned char control_cnt,control_flag; 

void main(void)
{
	Timer0Init();
	Timer1Init();
	STBY=1;//发动机使能引脚
	
    while(1)
	{
	    if(mode==0){
		    if (key_state){
			    mode=1;
				key_state=0;
				move_left();
	            move_right();
			}
		}
		if (mode==1){
			if(control_flag==1){
				control_flag=0;
				if (sensor_state==1){
					pwma=(pwma+1)%100;
				}
				if (sensor_state==2){
					pwma=(pwma+99)%100;
				}
				if (sensor_state==4){
					pwmb=(pwmb+1)%100;
				}
				if (sensor_state==8){
					pwmb=(pwmb+99)%100;
				}
				if (sensor_state==16){
					pwma=0;
					pwmb=0;
				}
				if (sensor_state==31){
					pwma=100;
					pwmb=100;
				}
			}
		}
    }
}
    
void Timer0_Routine() interrupt 1
{
	TL0 = 0x66;
	TH0 = 0xFC;	
	sensor_state=Sensor();
	if (++control_cnt >= 30) {
        control_cnt=0;
        control_flag=1;     
    }
	if (Key()){
	    key_state=1;
	}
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
