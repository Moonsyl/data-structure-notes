#include <iostream>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -1
#define MAXSIZE 100
typedef int Status;
typedef char SElemType;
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
int main(){
	char ch;
	SqStack S;
	InitStack(S);
	int flag=1;
	while(cin>>ch){
		if(ch=='{'||ch=='('||ch=='['){
			Push(S,ch);
		}else{
			if(StackEmpty(S)){
				flag = 0;
				break;
			}
			SElemType e;
			Pop(S,e);
			if((ch==']'&&e=='[')||(ch=='}'&&e=='{')||(ch==')'&&e=='(')){
				continue;
			}else{
				flag=0;
				break;
			}
		}
	}
	if(flag && !StackEmpty(S)){
		flag = 0;
	}
	cout << flag << endl;
	return 0;
}
