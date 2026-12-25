#include <REGX52.H>
unsigned char Sensor(void)
{	
	static unsigned char state;
	static unsigned char sensor_cnt[5];
	unsigned char i;
	for (i=0;i<5;i++)
	{
		if (((P2>>i)&1)==0){
		    if (sensor_cnt[i]<=3)sensor_cnt[i]++;
			else {
				state|=(1<<i);
			}
		}
		else{
		    sensor_cnt[i]=0;
			state&=~(1<<i);
		}
    }
	return state;
}

    	

