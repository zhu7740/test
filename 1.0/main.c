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
char pwma=100,pwmb=100;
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
				if((sensor_state&1)==0){
				    if(pwma+3<100){pwma=pwma+3;}else{pwma=100;}
					if(pwmb-3>0){pwmb=pwmb-3;}else{pwmb=0;}
				}
				if(((sensor_state>>1)&1)==0){
				    if(pwma+1<100){pwma=pwma+1;}else{pwma=100;}
					if(pwmb-1>0){pwmb=pwmb-1;}else{pwmb=0;}
				}
				if (((sensor_state>>3)&1)==0){
				    if(pwmb+1<100){pwmb=pwmb+1;}else{pwmb=100;}
					if(pwma-1>0){pwma=pwma-1;}else{pwma=0;}
				}
				if (((sensor_state>>4)&1)==0){
				    if(pwmb+3<100){pwmb=pwmb+3;}else{pwmb=100;}
					if(pwma-3>0){pwma=pwma-3;}else{pwma=0;}
				}
				if(((sensor_state>>3)&1)==1&&((sensor_state>>1)&1)==1&&((sensor_state>>4)&1)==1&&(sensor_state&1)==1){
				    pwma=30;
					pwmb=30;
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
	if (++control_cnt >= 10) {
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
