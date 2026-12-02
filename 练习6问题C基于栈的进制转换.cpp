#include <iostream>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -1
#define MAXSIZE 100
typedef int Status;
typedef int SElemType;
typedef struct{
	SElemType *top;
	SElemType *base;
	int stacksize;
}SqStack;
Status InitStack(SqStack &S){
	S.base=new SElemType[MAXSIZE];
	if(!S.base) exit(OVERFLOW);
	S.top=S.base;
	S.stacksize=MAXSIZE;
	return OK;
}
Status Push(SqStack &S,SElemType e){
	if(S.top-S.base==S.stacksize) return ERROR;
	*S.top++=e;
	return OK;
}
Status Pop(SqStack &S,SElemType &e){
	if(S.top==S.base) return ERROR;
	e=*--S.top;
	return OK;
}
void Er(SqStack &S,int n){
	int count=0;
	if(n==0){
		cout<<0;
	}
	while(n>0){
		Push(S,n%2);
		count++;
		n=n/2;
	}
	while(count){
		SElemType e;
		Pop(S,e);
		count--;
		cout<<e;
	}
	cout<<endl;
}
void Ba(SqStack &S,int n){
	int count=0;
		if(n==0){
		cout<<0;
	}
	while(n>0){
		Push(S,n%8);
		count++;
		n=n/8;
	}
	while(count){
		SElemType e;
		Pop(S,e);
		count--;
		cout<<e;
	}
	cout<<endl;
}
void ShiLiu(SqStack &S,int n){
	int count=0;
		if(n==0){
		cout<<0;
	}
	while(n>0){
		Push(S,n%16);
		count++;
		n=n/16;
	}
	while(count){
		SElemType e;
		Pop(S,e);
		if(e>=0&&e<=9){
			cout<<e;
		}else{
			cout<<(char)(e-10+'A');
		}
		count--;
	}
	cout<<endl;
}
int main(){
	int n;
	cin>>n;
	SqStack S;
	InitStack(S);
	Er(S,n);
	Ba(S,n);
	ShiLiu(S,n);
	return 0;
}
