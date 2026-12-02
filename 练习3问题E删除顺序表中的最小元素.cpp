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
Status CreatList(SqList L,int n){
	L->len=n;
	if(n<=0){
		L->elem=NULL;
		return OK;
	}
	L->elem=(ElemType *)malloc(n*sizeof(ElemType));
	if(L->elem==NULL) return OVERFLOW;
	for(int i=0;i<n;i++){
		scanf("%d",&L->elem[i]);
	}
	return OK;
}
int main(){
	SqList L;
	int n,flag=0;
	scanf("%d",&n);
	L=(SqList)malloc(sizeof(struct S));
	CreatList(L,n);
	int min=L->elem[0];
	for(int i=1;i<n;i++){
		if(L->elem[i]<min){
			min=L->elem[i];
			flag=i;
		}
	}
	L->elem[flag]=L->elem[L->len-1];
	L->len--;
	printf("%d\n",min);
	for(int i=0;i<L->len;i++){
		printf("%d ",L->elem[i]);
	}
	free(L->elem);
    free(L);
	return 0;
}
