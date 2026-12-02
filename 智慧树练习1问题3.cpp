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
	int value,count;
}Count;
Status InitList(SqList &L){
	L.elem=new ElemType[MAXSIZE];
	if(!L.elem) exit(OVERFLOW);
	L.length=0;
	return OK;
}
Count Select(SqList &L){
	Count c1,c2;
	c1.count=0;
	c1.value=0;
	c2.count=0;
	c2.value=0;
	int t=L.elem[0];
	c1.count++;
	c1.value=L.elem[0];
	for(int i=1;i<L.length;i++){
		if(L.elem[i]==t){
			c1.count++;
		 }else if(L.elem[i]!=t){
		 	if(c1.count>c2.count){
		 	    c2.count=c1.count;
			    c2.value=c1.value;
		    	c1.count=1;
			    t=L.elem[i];
			    c1.value=L.elem[i];
			 }else{
			 	c1.count=1;
			    t=L.elem[i];
			    c1.value=L.elem[i];
			 }	
		}
	}
	if(c1.count > c2.count){
		c2.count = c1.count;
		c2.value = c1.value;
	}
	return c2;
}
int main(){
	int n;
	SqList L;
	scanf("%d",&n);
	InitList(L);
	L.length=n;
	for(int i=0;i<n;i++){
		scanf("%d",&L.elem[i]);
	}
	Count c;
	c=Select(L);
	printf("%d %d",c.value,c.count);
	return 0;
}
