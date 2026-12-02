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
		L.elem[j-1]=L.elem[j];
	}
	L.length--;
	return OK;
}
Status DestroyList(SqList &L)
{
    delete[] L.elem;
    L.elem = NULL;
    L.length = 0;
    return OK;
}
void Merge(SqList A,SqList B,SqList &C){
	InitList(C);
	int a=0,b=0,c=0;
	while(a < A.length && b < B.length){
		if(A.elem[a]<=B.elem[b]){
			C.elem[c]=A.elem[a];
			a++; c++;
		}
		else {
			C.elem[c]=B.elem[b];
			b++; c++;
		}
	}
	while(a < A.length){
		C.elem[c]=A.elem[a];
			a++; c++;
	}
	while(b < B.length){
		C.elem[c]=B.elem[b];
			b++; c++;
	}
	C.length=c;
}
int main(){
	int n,m;
	SqList A,B,C;
	InitList(A);InitList(B);
	cin>>n;
	for(int i=0;i<n;i++){
		cin>>A.elem[i];
	}
	A.length = n;  // ！！必须设置长度
	cin>>m;
	for(int i=0;i<m;i++){
		cin>>B.elem[i];
	}
	B.length = m;  // ！！必须设置长度
	Merge(A,B,C);
	for(int i=0;i<C.length;i++){
		cout<<C.elem[i]<<" ";
	}
	cout<<endl;
	DestroyList(A);
    DestroyList(B);
    DestroyList(C);
	return 0;
}
