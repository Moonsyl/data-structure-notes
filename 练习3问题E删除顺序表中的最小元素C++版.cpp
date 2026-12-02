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
void FindMin(SqList &L,int &i,ElemType &min){
	i=1;
	min=L.elem[0];
	for(int j=0;j<L.length;j++){
		if(L.elem[j]<min){
			min=L.elem[j];
			i=j+1;
		}
	}
}
void ListDelete(SqList &L,int i){
	L.elem[i-1]=L.elem[L.length-1];
	L.length--;
}
int main(){
	int n,t,min;
	cin>>n;
	SqList L;
	InitList(L);
	for(int i=0;i<n;i++){
		cin>>L.elem[i];
	}
	L.length=n;
	FindMin(L,t,min);
	cout<<min<<endl;
	ListDelete(L,t);
	for(int i=0;i<L.length;i++){
		cout<<L.elem[i]<<" ";
	}
	return 0;
}
