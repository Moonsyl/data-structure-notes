#include <iostream>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -1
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
Status ListInsert(SqList &L,int i,ElemType e){
	if(i<1||i>L.length+1) return ERROR;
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
		L.elem[i-1]=L.elem[i];
	}
	L.length--;
	return OK;
}
Status Delete(SqList &L,int min,int max){
	int cout=0,t=L.length;
	if(min>max) return ERROR;
	for(int i=0;i<L.length;i++){
		if(L.elem[i]<min){
			L.elem[cout]=L.elem[i];
			cout++;
		}
		else if(L.elem[i]>max){
			L.elem[cout]=L.elem[i];
			cout++;
		}
	}
	L.length=cout;
	if(t==cout) return ERROR;
	return OK;
}
int main(){
	int n,min,max;
	Status a;
	cin>>n;
	SqList L;
	InitList(L);
	for(int i=0;i<n;i++){
		cin>>L.elem[i];
	}
	L.length=n;
	cin>>min>>max;
	a=Delete(L,min,max);
	if(a==ERROR){
		cout<<-1<<endl;
	}else{
		for(int i=0;i<L.length;i++){
			cout<<L.elem[i]<<" ";
		}
		cout<<endl;
	}
	return 0;
}
