#include <iostream>
using namespace std;
#define OK 1
#define ERROR 0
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
Status ListInsert(SqList &L,int i,ElemType e){
	if(i<1||i>L.length+1) return ERROR;
	if(L.length==MAXSIZE) return ERROR;
	for(int j=L.length-1;j>=i-1;j--){
		L.elem[j+1]=L.elem[j];
	}
	L.elem[i-1]=e;
	L.length++;
	return OK;
}
Status ListDelete(SqList &L,int i,ElemType &e){
	if(i<1||i>L.length) return ERROR;
	e=L.elem[i-1];
	for(int j=i;j<L.length;j++){
		L.elem[j-1]=L.elem[j];
	}
	L.length--;
	return OK;
}
Status ListInsert1(SqList &L,ElemType e){
	if(L.length>=MAXSIZE) return OK;
	int j=L.length-1;
	while(j>=0&&L.elem[j]>=e){
		L.elem[j+1]=L.elem[j];
		j--;
	}
	L.elem[j+1]=e;
	L.length++;
	return OK;
} 
Status Reverse(SqList &L){
	int i=0,j=L.length-1;
	while(i<j){
		ElemType temp=L.elem[i];
		L.elem[i]=L.elem[j];
		L.elem[j]=temp;
		i++;
		j--;
	}
	return OK;
}
Status ListDelete1(SqList &L,ElemType e){
	int j=0;
	for(int i=0;i<L.length;i++){
		if(L.elem[i]!=e){
			L.elem[j]=L.elem[i];
			j++;
		}
	}
	L.length=j;
}
int main(){
	int n;
	ElemType e;
	SqList L;
	InitList(L);
	cin>>n;
	L.length=n;
	for(int i=0;i<n;i++){
		cin>>L.elem[i];
	}
	Reverse(L);
	for(int i=0;i<L.length;i++){
		cout<<L.elem[i]<<" ";
	}
	return 0;
}
