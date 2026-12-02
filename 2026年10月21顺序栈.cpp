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
	if(S.top==S.base) return ERROR;
	e=*--S.top;
	return OK;
}
Status StackEmpty(SqStack S){
	if(S.top==S.base) return OK;
	return ERROR;
}
int StackLength(SqStack S){
	return S.top-S.base;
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
void DestoryStack(SqStack &S){
	delete[] S.base;
	S.base=NULL;
	S.top=NULL;
	S.stacksize=0;
}
Status ClearStack(SqStack &S){
	S.top=S.base;
	return OK;
}
Status StackFull(SqStack S){
	if(S.top-S.base==S.stacksize){
		return OK;
	}else{
		return ERROR;
	}
}
Status GetTop(SqStack S,SElemType &e){
	if(StackEmpty(S)) return ERROR;
	e=*(S.top-1);
	return OK;
}
int main(){
	SqStack S;
	InitStack(S);
	int n;
	cin>>n;
	SElemType e,e2;
	for(int i=0;i<n;i++){
		cin>>e;
		Push(S,e);
	}
	StackTraverse(S);
	SElemType top_e;          
	GetTop(S, top_e); 
	cout<<top_e<<endl;
	Pop(S, e2); 
	StackTraverse(S);
	return 0;
}
