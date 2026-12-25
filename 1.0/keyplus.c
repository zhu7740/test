#include <REGX52.H>
#include "keyplus.h"

volatile unsigned char a[4];

struct Keyplus{
    unsigned char state;
	unsigned int ms;
}key[4];

void  Keyplus(void)
{
	switch (key[0].state){
		case 0:
			if (P3_1==0){
			    key[0].state=1;
				key[0].ms=0;
			}
			break;
		case 1:
			if (key[0].ms<=250)key[0].ms++;
		    if(P3_1==0 && key[0].ms>=20){
			    key[0].state=2;
				key[0].ms=0;
			}
            else if (P3_1==1){
			    key[0].state=0;
			}	
			break;
	    case 2:
			if (key[0].ms<=250)key[0].ms++;
		    if (P3_1==1 && key[0].ms<200){
			    a[0]=1;
				key[0].state=0;
			}
			else if (P3_1==1 && key[0].ms>=200){
			    a[0]=2;
				key[0].state=0;
			}
			break;
    }
    switch (key[1].state) {
        case 0:
            if (P3_0 == 0) {
                key[1].state = 1;
                key[1].ms = 0;
            }
            break;
        case 1:
            if (key[1].ms<=250)key[1].ms++;
            if (P3_0 == 0 && key[1].ms >= 20) {
                key[1].state = 2;
                key[1].ms = 0;
            } else if (P3_0 == 1) {
                key[1].state = 0;
            }
            break;
        case 2:
            if (key[1].ms<=250)key[1].ms++;
            if (P3_0 == 1 && key[1].ms < 200) {
                a[1] = 1;
                key[1].state = 0;
            } else if (P3_0 == 1 && key[1].ms >= 200) {
                a[1] = 2;
                key[1].state = 0;
            }
            break;
    }

    switch (key[2].state) {
        case 0:
            if (P3_2 == 0) {
                key[2].state = 1;
                key[2].ms = 0;
            }
            break;
        case 1:
            if (key[2].ms<=250)key[2].ms++;
            if (P3_2 == 0 && key[2].ms >= 20) {
                key[2].state = 2;
                key[2].ms = 0;
            } else if (P3_2 == 1) {
                key[2].state = 0;
            }
            break;
        case 2:
            if (key[2].ms<=250)key[2].ms++;
            if (P3_2 == 1 && key[2].ms < 200) {
                a[2] = 1;
                key[2].state = 0;
            } else if (P3_2 == 1 && key[2].ms >= 200) {
                a[2] = 2;
                key[2].state = 0;
            }
            break;
    }

    switch (key[3].state) {
        case 0:
            if (P3_3 == 0) {
                key[3].state = 1;
                key[3].ms = 0;
            }
            break;
        case 1:
            if (key[3].ms<=250)key[3].ms++;
            if (P3_3 == 0 && key[3].ms >= 20) {
                key[3].state = 2;
                key[3].ms = 0;
            } else if (P3_3 == 1) {
                key[3].state = 0;
            }
            break;
        case 2:
            if (key[3].ms<=250)key[3].ms++;
            if (P3_3 == 1 && key[3].ms < 200) {
                a[3] = 1;
                key[3].state = 0;
            } else if (P3_3 == 1 && key[3].ms >= 200) {
                a[3] = 2;
                key[3].state = 0;
            }
            break;
    }
}

    	

