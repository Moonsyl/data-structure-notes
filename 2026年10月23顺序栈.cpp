#include <iostream>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -1
#define MAXSIZE 100
typedef int SElemType;
typedef int Status;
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
	if(S.base==S.top) return ERROR;
	e=*--S.top;
	return OK;
}
Status GetTop(SqStack S,SElemType &e){
	if(S.base==S.top) return ERROR;
	e=*(S.top-1);
	return OK;
}
Status StackEmpty(SqStack S){
	if(S.base==S.top) return OK;
	return ERROR;
}
void StackTraverse(SqStack S){
	SElemType *p;
	p=S.base;
	while(p!=S.top){
		cout<<*p<<" ";
		p++;
	}
	cout<<endl;
}
int main(){
	int n;
	SElemType e,e1,e2;
	cin>>n;
	SqStack S;
	InitStack(S);
	for(int i=0;i<n;i++){
		cin>>e;
		Push(S,e);
	}
	StackTraverse(S);
	Pop(S,e1);
	StackTraverse(S);
	cout<<e1<<endl;
	GetTop(S,e2);
	StackTraverse(S);
	cout<<e2<<endl;
	return 0;
}
