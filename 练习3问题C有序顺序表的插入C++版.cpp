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
	if(i<1||i>L.length+1) return ERROR;
	for(int j=L.length-1;j>=i-1;j--){
		L.elem[j+1]=L.elem[j];
	}
	L.elem[i-1]=e;
	L.length++;
	return OK; 
}
int LocateElem(SqList L,ElemType e){
	for(int i=0;i<L.length;i++){
		if(L.elem[i]>=e){
			return i+1; 
		}
	}
	return 0; 
}
int main(){
	int n;
	ElemType e;
	SqList L;
	cin>>n;
	InitList(L);
	for(int i=0;i<n;i++){
		cin>>L.elem[i];
	}
	L.length=n;//!!!!一定不要忘记对L.length赋值，不然没有输出结果 
	cin>>e;
	int t=LocateElem(L,e);
	ListInsert(L,t,e);
	for(int i=0;i<L.length;i++){
		cout<<L.elem[i]<<" ";
	}
	return 0;
}
