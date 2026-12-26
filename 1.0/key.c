#include <REGX52.H>

unsigned char Key(void)
{
	static unsigned char time;
	if (P3_1==0){
		if (time<20){
			time++;
		}
		else{
			time=0;
			return 1;
		}
	}
	else{
	    time=0;
	}
    return 0;
}

    	

