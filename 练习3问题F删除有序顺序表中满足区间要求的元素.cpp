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
	int n,min,max,count=0;
	L=(SqList)malloc(sizeof(struct S));
	scanf("%d",&n);
	CreatList(L,n);
	scanf("%d%d",&min,&max);
	if(max<min||min>L->elem[L->len-1]){
		printf("%d",-1);
		return 0;
	}
	for(int i=0;i<L->len;i++){
		if(L->elem[i]>=min&&L->elem[i]<=max){
			continue;
		}else{
			L->elem[count]=L->elem[i];
			count++;
		}
	}
	L->len=count;
	for(int i=0;i<L->len;i++){
		printf("%d ",L->elem[i]);
	}
	free(L->elem);
	free(L);
	return 0;
}
