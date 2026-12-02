#include <iostream>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -1
#define MAXSIZE 100
typedef int SElemType;
typedef int QElemType;
typedef int Status;
typedef struct{
	SElemType *top;
	SElemType *base;
	int stacksize;
}SqStack;
typedef struct{
	QElemType *base;
	int front;
	int rear;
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
Status StackEmpty(SqStack S){
	if(S.top==S.base) return OK;
	return ERROR;
}
Status InitQueue(SqQueue &Q){
	Q.base=new QElemType[MAXSIZE];
	if(!Q.base) return ERROR;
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
	if(Q.front==Q.rear) return OK;
	e=Q.base[Q.front];
	Q.front=(Q.front+1)%MAXSIZE;
	return OK;
}
Status QueueEmpty(SqQueue Q){
	if(Q.rear==Q.front) return OK;
	return ERROR;
}
Status HuiWen(int n){
	int flag=1;
	SqQueue Q;
	SqStack S;
	InitQueue(Q);
	InitStack(S);
	int t=n%10;
	EnQueue(Q,t);
	Push(S,t);
	n=n/10;
	while(n){
		int r=n%10;
		EnQueue(Q,r);
		Push(S,r); 
		n=n/10;
	}
	while(!StackEmpty(S)&&!QueueEmpty(Q)){
		int e1,e2;
		Pop(S,e1);
		DeQueue(Q,e2);
		if(e1!=e2){
			flag=0;
			break;
		}
	}
	if(flag==0){
		return ERROR;
	}else{
		return OK;
	}
}
int main(){
	int n;
	cin>>n;
	if(HuiWen(n)){
		cout<<1;
	}else{
		cout<<0;
	}
	return OK;
}
