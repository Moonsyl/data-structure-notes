#include <stdio.h>

#include <stdlib.h>

struct BookLib   //定义图书结构体

{

    char name[12]; //书名

    int num; //购买数量

    float price; //书的单价

    float SumMoney; //每种书的总金额

};

void InputInfo(struct BookLib *B,float *T) //函数声明

{
	for(int i=0;i<4;i++){
		scanf("%s%d%f",B[i].name,&B[i].num,&B[i].price);
		B[i].SumMoney=B[i].num*B[i].price;
		*T=*T+B[i].SumMoney;
	}
}

void OutputInfo(struct BookLib *B,float T) //函数声明

{printf("购书清单：\n");
    printf("书名 数量 单价 合计\n");
    for(int i=0;i<4;i++){
        printf("%s %d %.2f %.2f\n",B[i].name,B[i].num,B[i].price,B[i].SumMoney);
         
    }
    printf("购书金额总计：%.2f",T);
}

int main()

{

        struct BookLib Book[4];//结构体数组

float Total=0; //购书总金额

        InputInfo(Book,&Total);

        OutputInfo(Book,Total);

}


