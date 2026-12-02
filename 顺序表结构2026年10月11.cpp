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
//初始化 
Status InitList(SqList &L){
	L.elem=new ElemType[MAXSIZE];
	if(!L.elem) exit(OVERFLOW);
	L.length=0;
	return OK;
} 
//插入 
Status ListInsert(SqList &L,int i,ElemType e){
	if(i<1||i>L.length+1) return ERROR;
	if(L.length==MAXSIZE) return ERROR;//第一次没有写，检查后补的 
	for(int j=L.length-1;j>=i-1;j--){
		L.elem[j+1]=L.elem[j];
	}
	L.elem[i-1]=e;
	L.length++;
	return OK;
}
//删除 
Status ListDelete(SqList &L,int i,ElemType &e){
	if(i<1||i>L.length) return ERROR;
	e=L.elem[i-1];
	for(int j=i;j<L.length;j++){
		L.elem[j-1]=L.elem[j];
	}
	L.length--;
	return OK;
}
//按位取值 
Status GetElem(SqList L,int i,ElemType &e){
	if(i<1||i>L.length) return ERROR;
	e=L.elem[i-1];
	return OK;
}
//查找 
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
	ElemType e,p;
	cin>>n;
	SqList L;
	InitList(L);
	for(int i=0;i<n;i++){
		cin>>L.elem[i];
	}
	L.length=n;
	PrintList(L);
	ListInsert(L,2,9);
	PrintList(L);
	ListDelete(L,4,e);
	PrintList(L);
	cout<<e<<endl;
	GetElem(L,5,p);
	cout<<p<<endl;
	int t=LocateElem(L,2);
	cout<<t<<endl;
	return 0;
} 
