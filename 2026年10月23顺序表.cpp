#include <iostream>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -1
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
	if(L.length>=MAXSIZE) return ERROR;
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
		L.elem[j-1]=L.elem[j];
	}
	L.length--;
	return OK;
}
Status GetElem(SqList L,int i,ElemType &e){
	if(i<1||i>L.length) return ERROR;
	e=L.elem[i-1];
	return OK;
}
int LocateElem(SqList L,ElemType e){
	for(int i=0;i<L.length;i++){
		if(L.elem[i]==e){
			return i+1;
		}
	}
	return 0;
}
void PrintList(SqList L){
	for(int i=0;i<L.length;i++){
		cout<<L.elem[i]<<" ";
	}
	cout<<endl;
}
int main(){
	int n;
	SqList L;
	cin>>n;
	InitList(L);
	L.length=n;
	for(int i=0;i<n;i++){
		cin>>L.elem[i];
	}
	PrintList(L);
	ListInsert(L,2,99);
	PrintList(L);
	ElemType e;
	ListDelete(L,3,e);
	PrintList(L);
	cout<<e<<endl;
	return 0;
}
