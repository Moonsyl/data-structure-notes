#include<stdlib.h>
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
Status CreatList(SqList L,int n){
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
	int n,i;
	SqList L;
	L=(SqList)malloc(sizeof(struct S));
	scanf("%d",&n);
	CreatList(L,n);
	scanf("%d",&i);
	if(i<=0||i>n)
	{
		printf("%d",-1);
		return 0;
	}
	for(int t=i-1;t<L->len;t++){
		L->elem[t]=L->elem[t+1];
	}
	L->len--;
	for(int j=0;j<L->len;j++){
		printf("%d ",L->elem[j]);
	}
	return 0;
}
