#include <iostream>
using namespace std;
#define OK 1
#define OVERFLOW -1
#define ERROR 0
#define MAXSIZE 10005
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
Status GetTop(SqStack S,SElemType &e){
	if(S.top==S.base) return ERROR;
	e=*(S.top-1);
	return OK;
}
int main(){
	int n;
	char ch;
	SElemType e;
	cin>>n;
	while(n!=0){
		SqStack S;
	InitStack(S);
		for(int i=0;i<n;i++){
		cin>>ch;
		if(ch=='P'){
			cin>>e;
			Push(S,e);
		}else if(ch=='O'){
			Pop(S,e);
		}else if(ch=='A'){
			if(GetTop(S,e)){
				cout<<e<<endl;
			}else{
				cout<<'E'<<endl;
			}
		}
	}
	cin>>n;
	}
	return 0;
}
