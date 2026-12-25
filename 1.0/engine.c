#include <REGX52.H>

sbit AIN2 = P1^1;
sbit AIN1 = P1^2;
sbit BIN1 = P1^4;
sbit BIN2 = P1^5;

void move_left(void){
	AIN1=0;
	AIN2=1;
}

void unmove_left(void){
	AIN1=1;
	AIN2=0;
}

void stop_left(void){
	AIN1=0;
	AIN2=0;
}

void stopimm_left(void){
	AIN1=1;
	AIN2=1;
}

void move_right(void){
	BIN1=1;
	BIN2=0;
}

void unmove_right(void){
	BIN1=0;
	BIN2=1;
}

void stop_right(void){
	BIN1=0;
	BIN2=0;
}

void stopimm_right(void){
	BIN1=1;
	BIN2=1;
}