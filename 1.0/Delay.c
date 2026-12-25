#include <INTRINS.H>
void Delay(unsigned int n)		//@11.0592MHz
{
		unsigned char i, j;
		while (n--){
		_nop_();
		i = 2;
		j = 199;
		do
		{
			while (--j);
		} while (--i);
	}
}