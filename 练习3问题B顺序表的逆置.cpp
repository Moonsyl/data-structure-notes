#include <stdlib.h>
#include <stdio.h>
#define OK 1
#define OVERFLOW -2
typedef int ElemType;
typedef int Status;
typedef struct S{
	ElemType *elem;
	int len;
	int size;
	int inc;
}*SqList;
Status CreateList(SqList L,int n){
	L->len=n;
	if(n<=0){
		L->elem=NULL;
		return OK;
	}
	L->elem=(ElemType *)malloc(n*sizeof(ElemType));
	if(L->elem==NULL)return OVERFLOW;
	for(int i=0;i<n;i++){
		scanf("%d",&L->elem[i]);
	}
	return OK;
}
int main(){
	SqList L;
	// 重点：给结构体本身分配内存！
	L = (SqList)malloc(sizeof(struct S));
	int n;
	scanf("%d",&n);
	CreateList(L,n);
	for(int i=L->len-1;i>=0;i--){
		printf("%d ",L->elem[i]);
	}
	return 0;
}
