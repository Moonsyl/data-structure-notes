#include <stdio.h>

int main()
{
	short int x;
	char x0,x1;
	x = 0x1122;
	x0 = ((char *)&x)[0];//低地址单元
	x1 = ((char *)&x)[1];//高地址单元
	printf("[%x] = %x\n ",&x,x);
	printf("[%x] = %x\n",&x0,x0);
	printf("[%x] = %x",&x1,x1);
	return 0;
}

