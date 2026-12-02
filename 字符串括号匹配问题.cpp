#include <iostream>
using namespace std;
#define OK 1
#define OVERFLOW -2
#define ERROR 0
#define MAXSIZE 100
typedef char SElemType;
typedef char QElemType;
typedef int Status;
typedef struct{
	SElemType *top;
	SElemType *base;
	int stacksize;
}SqStack;
typedef struct{
	QElemType *base;
	int front,rear;
}SqQueue;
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
Status InitQueue(SqQueue &Q){
	Q.base=new QElemType[MAXSIZE];
	if(!Q.base) exit(OVERFLOW);
	Q.front=Q.rear=0;
	return OK;
}
Status EnQueue(SqQueue &Q,QElemType e){
	if((Q.rear+1)%MAXSIZE==Q.front) return ERROR;
	Q.base[Q.rear]=e;
	Q.rear=(Q.rear+1)%MAXSIZE;
	return OK;
}
Status DeQueue(SqQueue &Q,QElemType &e){
	if(Q.front==Q.rear) return ERROR;
	e=Q.base[Q.front];
	Q.front=(Q.front+1)%MAXSIZE;
	return OK;
}
Status StackEmpty(SqStack S){
	if(S.top==S.base) return OK;
	return ERROR;
}
Status QueueEmpty(SqQueue Q){
	if(Q.front==Q.rear) return OK;
	return ERROR;
}
int main(){
	string s;
	getline(cin,s);
	SqStack S;
	SElemType e1;
	int flag=1; 
	InitStack(S);
	for(int i=0;s[i]!='\0';i++){
		if(s[i]=='{'||s[i]=='['||s[i]=='<'||s[i]=='('){
			Push(S,s[i]);
		}else{
			Pop(S,e1);
			if((s[i]==')'&&e1=='(')||(s[i]==']'&&e1=='[')||(s[i]=='}'&&e1=='{')||(s[i]=='>'&&e1=='<')){
				continue;
			}else{
				flag=0;
				break;
			}
		}
	}
	if(flag==0){
		cout<<"²»Æ¥Åä";
	}else{
		cout<<"Æ¥Åä";
	}
	return 0;
} 
