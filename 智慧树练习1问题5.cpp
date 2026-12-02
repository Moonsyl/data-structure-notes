#include <stdlib.h>
#include <stdio.h>
#define OK 1
#define OVERFLOW -2
#define MAXSIZE 100
typedef int ElemType;
typedef int Status;
typedef struct{
	ElemType *elem;
	int length;
}SqList;
Status InitList(SqList &L){
	L.elem=new ElemType[MAXSIZE];
	if(!L.elem) exit(OVERFLOW);
	L.length=0;
	return OK;
}
void Insert(SqList &L,ElemType item){
	if(L.length >= MAXSIZE) return;
	int i=L.length-1,j;
	while(i>=0&&L.elem[i]>item){
			L.elem[i+1]=L.elem[i];
			i--;
	}
	L.elem[i+1]=item;
	L.length++;
}
int main(){
	SqList L;
	int n;
	ElemType item;
	InitList(L);
	scanf("%d%d",&n,&item);
	L.length=n;
	for(int i=0;i<n;i++){
		scanf("%d",&L.elem[i]);
	}
	Insert(L,item);
	for(int i=0;i<L.length;i++){
		printf("%d ",L.elem[i]);
	}
	return 0;
}
