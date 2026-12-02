#include <stdlib.h>
#include <stdio.h>
#define OK 1
#define OVERFLOW -1
typedef int ElemType;
typedef int Status;
typedef struct S{
	ElemType *elem;
	int len;
	int size;
	int inc;
}* SqList;
Status CreatList(SqList L,int n){
	L->len=n;
	L->len=n;
	L->inc=10;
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
	int n,item;
	L=(SqList)malloc(sizeof(struct S));
	
	scanf("%d",&n);
	
	CreatList(L,n);
	scanf("%d",&item);
	int t=L->len;
	for(int i=0;i<L->len;i++){
		if(L->elem[i]>item){
			t=i;
			break;
		}
	}
	if(L->len >= L->size){
		ElemType *newbase = (ElemType *)realloc(L->elem, (L->size + L->inc)*sizeof(ElemType));
		if(!newbase){
			free(L->elem);
			free(L);
			return -1;
		}
		L->elem = newbase;
		L->size += L->inc;
	}
	int j;
	for(j=L->len-1;j>=t;j--){
		L->elem[j+1]=L->elem[j];
	}
	L->elem[t]=item;
	L->len++;
	for(int i=0;i<L->len;i++){
		printf("%d ",L->elem[i]);
	}
	free(L->elem);
	free(L);
	return 0;
}

