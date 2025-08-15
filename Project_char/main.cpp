#include<stdio.h>
#include<string.h>
int main()
{
	float num1, num2, num3, num4;
	char typ[4];
	num1 = 59.622;
	num2 = 92.6327;

	memcpy(typ,&num1,2);
	memcpy(typ + 2, &num2, 2);

	memcpy(&num3, typ, 2);
	memcpy(&num4, typ + 2, 2);

	printf("输入前数字：%f %f\n",num1,num2);
	printf("输入后数字：%f %f\n",num3,num4);
}