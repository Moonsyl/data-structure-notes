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
Status CreatList(struct S *L,int n){
	L->len=n;
	if(n<0){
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
struct S sort(struct S A,int n,struct S B,int m){
	struct S C;
	C.elem=(ElemType *)malloc((m+n)*sizeof(ElemType));
	int count=0;
	for(int i=0;i<n;i++){
		C.elem[count]=A.elem[i];
		count++;
	}
	for(int i=0;i<m;i++){
		
		C.elem[count]=B.elem[i];
		count++;
	}
	for(int i=0;i<count-1;i++){
		for(int j=0;j<count-i-1;j++){
			if(C.elem[j]>C.elem[j+1]){
				int m=C.elem[j];
				C.elem[j]=C.elem[j+1];
				C.elem[j+1]=m;
			}
		}
	}
	C.len=count;
	return C;
}
int main(){
	struct S A,B;
	int n,m;
	scanf("%d",&n);
	CreatList(&A,n);
	scanf("%d",&m);
	CreatList(&B,m);
	struct S C=sort(A,n,B,m);
	for(int i=0;i<C.len;i++){
		printf("%d ",C.elem[i]);
	}
	free(A.elem);
	free(B.elem);
	free(C.elem);
	return 0;
}
