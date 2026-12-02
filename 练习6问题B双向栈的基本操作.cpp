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
Status StackEmpty(SqStack S){
	if(S.top==S.base) return OK;
	else return ERROR;
}
Status StackFull(SqStack S){
	if(S.top-S.base==S.stacksize) return OK;
	else return ERROR;
}
int main(){
	SElemType e;
	int n,e0,e1,d0,d1;
	cin>>n;
	SqStack S0,S1;
	InitStack(S0);
	InitStack(S1);
	cin>>e0>>e1>>d0>>d1;
	for(int i=0;i<e0;i++){
		cin>>e;
		Push(S0,e);
	}
	for(int i=0;i<e1;i++){
		cin>>e;
		Push(S1,e);
	}
	S0.stacksize=e0;
	S1.stacksize=e1;
	if(e0+e1==n){
		cout<<1<<endl;
	}else{
		cout<<0<<endl;
	}
	for(int i=0;i<d0;i++){
		Pop(S0,e);
		cout<<e<<" ";
	}
	if(StackEmpty(S0)){
		cout<<0<<endl;
	}else{
		cout<<1<<endl;
	}
	for(int i=0;i<d1;i++){
		Pop(S1,e);
		cout<<e<<" ";
	}
	if(StackEmpty(S1)){
		cout<<0<<endl;
	}else{
		cout<<1<<endl;
	}
	return 0;
}
