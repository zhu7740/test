#include <REGX52.H>

void Delay20ms()		//@11.0592MHz
{
	unsigned char i, j, k;
	i = 1;
	j = 216;
	k = 35;
	do
	{
		do
		{
			while (--k);
		} while (--j);
	} while (--i);
}

void main()
{
	P1_0=1;
	P1_1=1;
	P1_2=0;
	P1_3=1;
	P1_4=1;
	P1_5=0;
	P1_6=1;
	while(1){
		if (P2_0==0){
			Delay20ms();
			while(P2_0==0);
			Delay20ms();
			P1_1=~P1_1;
			
		}
		if (P2_1==0){
			Delay20ms();
			while(P2_1==0);
			Delay20ms();
			P1_2=~P1_2;
			
		}
		if (P2_2==0){
			Delay20ms();
			while(P2_2==0);
			Delay20ms();
			P1_4=~P1_4;
			
		}	
		if (P2_3==0){
			Delay20ms();
			while(P2_3==0);
			Delay20ms();
			P1_5=~P1_5;
		}
		if (P2_4==0){
			Delay20ms();
			while(P2_4==0);
			Delay20ms();	
			P1_5=~P1_5;
		}
		
	}
}