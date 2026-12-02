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
void Reverse(SqList &L, int left, int right)
{
    ElemType temp;
    while(left < right)
    {
        temp = L.elem[left];
        L.elem[left] = L.elem[right];
        L.elem[right] = temp;
        left++;
        right--;
    }
}
void Remove(SqList &L,int p){
    int n = L.length;
    if(p <=0 || p >= n) return;
    Reverse(L,0,p-1);
    Reverse(L,p,n-1);
    Reverse(L,0,n-1);
}
int main(){
	SqList L;
	InitList(L);
	int n,p;
	scanf("%d%d",&n,&p);
	L.length=n;
	for(int i=0;i<n;i++){
		scanf("%d",&L.elem[i]);
	}
	Remove(L,p);
	for(int i=0;i<n;i++){
		printf("%d ",L.elem[i]);
	} 
	return 0;
}
/*将左移变成翻转问题，可以将时间复杂度降下来，但是
不容易想到翻转写法*/
