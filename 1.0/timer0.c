#include <REGX52.H>

void Timer0Init(void)		//1毫秒@11.0592MHz
{
	TMOD &= 0xF0;		//设置定时器模式
	TMOD |= 0x01;		//设置定时器模式
	TL0 = 0x66;		//设置定时初值
	TH0 = 0xFC;		//设置定时初值
	TF0 = 0;		//清除TF0标志
	TR0 = 1;	
    ET0=1;
	EA=1;
	PT0=0;
}

/*
void Timer0_Routine() interrupt 1
{
    static unsigned int count;
	TL0 = 0x66;
	TH0 = 0xFC;	
	count++;
	if (count==1000){
	    
	}
}
*/

void Timer1Init(void)
{
    TMOD &= 0x0F;       // 保留 Timer0 配置
    TMOD |= 0x20;       // Timer1 模式2：8位自动重装
    TH1 = 0x48;         // 256 - 184 = 72
    TL1 = 0x48;         // 约 200μs @11.0592MHz, 12T
    TF1 = 0;
    ET1 = 1;
    PT1 = 1;            // 高优先级，保证 PWM 不被 Sensor 拖慢
    TR1 = 1;
}