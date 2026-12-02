#include <stdio.h>

#include <stdlib.h>

typedef struct  //定义结构体类型

{

        char title[20]; //图书名称

        char author[15]; //作者

        int pages; //页数

        float price; //价格

}Book;

int main()

{

        Book *p;
        
        p=( Book *)malloc(sizeof(Book)); //分配一个结构体变量所用的空间
scanf("%s%s%d%f",p->title,p->author,&p->pages,&p->price);
printf("Title Author Pages Price\n");
printf("%s %s %d %.2f",p->title,p->author,p->pages,p->price); 

        free(p); //释放内存

       return 0;

}
