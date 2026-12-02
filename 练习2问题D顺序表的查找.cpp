#include <stdlib.h>

#include <stdio.h>
#define MAXSIZE 10000
#define OK                1

#define OVERFLOW        -2

typedef int ElemType;

typedef int Status;

typedef struct S{
 ElemType *elem;    // 存储空间基址

 int       len;     // 当前长度

 int       size;    // 当前分配的存储容量，以sizeof(ElemType)为单位

 int       inc;     // 每次存储空间扩容的增量

} *SqList;    // 顺序表类型(定义为指针类型，可实现完全动态存储分配和回收) 
Status InitList(SqList L){
    L->elem = (ElemType*)malloc(MAXSIZE * sizeof(ElemType));
	if(!L->elem)exit(OVERFLOW);
	L->len=0;
	L->size=MAXSIZE;
	L->inc=100;
	return OK;
}
int main(){
	int e;
	SqList L;
	L = (SqList)malloc(sizeof(*L));
    if(!L) exit(OVERFLOW);
    InitList(L);
	scanf("%d",&L->len);
	for(int i=0;i<L->len;i++){
		scanf("%d",&L->elem[i]);
	}
	scanf("%d",&e);
	int i; 
	for(i=0;i<L->len;i++){
		if(L->elem[i]==e){
			printf("%d",i+1);
			break;
		}
	}
	if(i>=L->len){
		printf("%d",-1);
	}
	free(L->elem);
	free(L);
	return 0;
} 

