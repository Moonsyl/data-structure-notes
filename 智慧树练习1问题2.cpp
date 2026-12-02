#include <stdio.h>
#include <stdlib.h>
#define OK 1
#define OVERFLOW -2
#define MAXSIZE 100
typedef int ElemType;
typedef int Status;
typedef struct{
	ElemType *elem;
	int length;
}SqList;
typedef struct{
	int z,f,l;
}Count;
Status InitList(SqList &L){
	L.elem=new ElemType[MAXSIZE];
	if(!L.elem) exit(OVERFLOW);
	L.length=0;
	return OK;
}
Count select(SqList &L){
	Count c;
	c.z = 0;
	c.f = 0;
	c.l = 0;
	for(int i=0;i<L.length;i++){
		if(L.elem[i]<0){
			c.f++;
		}
		else if(L.elem[i]>0){
			c.z++;
		}
		else if(L.elem[i]==0){
			c.l++;
		}
	}
	return c;
}
int main(){
	int n;
	SqList L;
	InitList(L);
	scanf("%d",&n);
	L.length=n;
	for(int i=0;i<L.length;i++){
		scanf("%d",&L.elem[i]);
	}
	Count c;
	c=select(L);
	printf("%d %d %d",c.f,c.l,c.z);
	delete[] L.elem; 
	return 0;
}
