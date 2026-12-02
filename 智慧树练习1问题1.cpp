#include <stdio.h>
#include <stdlib.h>
#define OK 1
#define OVERFLOW -2
#define MAXSIZE 100
typedef int ElemType;
typedef int Status;
typedef struct {
	ElemType *elem;
	int length;
}SqList;
Status InitList(SqList &L){
	L.elem=new ElemType[MAXSIZE];
	if(!L.elem) exit(OVERFLOW);
	L.length=0;
	return OK;
}
Status ReverseList(SqList &L){
	int i=0,j=L.length-1;
	ElemType t;
	while(i<j){
		t=L.elem[i];
		L.elem[i]=L.elem[j];
		L.elem[j]=t;
		i++;
		j--;
	}
	return OK;
}
int main(){
	SqList L;
	InitList(L);
	int n;
	scanf("%d",&n);
	L.length=n;
	for(int i=0;i<n;i++){
		scanf("%d",&L.elem[i]);
	}
	ReverseList(L);
	for(int i=0;i<n;i++){
		printf("%d ",L.elem[i]);
	}
	delete[] L.elem;
	return 0;
}

