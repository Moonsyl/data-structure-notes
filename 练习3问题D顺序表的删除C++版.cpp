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
Status ListDelete(SqList &L,int i,ElemType &e){
	if(i<1||i>L.length) return ERROR;
	e=L.elem[i-1];
	for(int j=i;j<L.length;j++){
		L.elem[j-1]=L.elem[j];
	}
	L.length--;
	return OK;
} 
int main(){
	int n,r,m;
	cin>>n;
	SqList L;
	InitList(L);
	for(int i=0;i<n;i++){
		cin>>L.elem[i];
	}
	cin>>r;
	L.length=n;
	Status t=ListDelete(L,r,m);
	if(t==ERROR){
		cout<<-1<<endl;
	}else{
		for(int i=0;i<L.length;i++){
			cout<<L.elem[i]<<" ";
		}
	}
	return 0;
}
