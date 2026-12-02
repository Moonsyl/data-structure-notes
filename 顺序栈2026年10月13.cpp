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
SElemType GetTop(SqStack S){
	if(S.top==S.base)
	  return ERROR;
	else
	  return *(S.top-1);
}
Status StackEmpty(SqStack S){
	if(S.top==S.base)
	 return OK;
	else
	  return ERROR;
}
void StackTraverse(SqStack S){
	if(StackEmpty(S)){
		cout<<"Õ»Îª¿Õ"<<endl;
		return;
	}
	SElemType *p=S.base;
	while(p!=S.top){
		cout<<*p<<" ";
		p++;
	}
	cout<<endl;
}
int main(){
	int n;
	SElemType x,e;
	SqStack S;
	InitStack(S);
	cin>>n;
	for(int i=0;i<n;i++){
		cin>>x;
		Push(S,x);
	}
	StackTraverse(S);
	Pop(S,e);
	cout<<"³öÕ»ÔªËØ"<<e<<endl;
	StackTraverse(S);
	SElemType q=GetTop(S);
	cout<<"Õ»¶¥ÔªËØ"<<q<<endl; 
	return 0;
}
