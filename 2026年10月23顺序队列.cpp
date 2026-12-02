#include <iostream>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -1
#define MAXSIZE 100
typedef int QElemType;
typedef int Status;
typedef struct{
	QElemType *base;
	int front;
	int rear;
}SqQueue;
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
void QueueTraverse(SqQueue Q){
	int q=Q.front;
	while(q!=Q.rear){
		cout<<Q.base[q]<<" ";
		q=(q+1)%MAXSIZE;
	}
	cout<<endl;
}
int main(){
	int n;
	QElemType e,e1;
	cin>>n;
	SqQueue Q;
	InitQueue(Q);
	for(int i=0;i<n;i++){
		cin>>e;
		EnQueue(Q,e);
	}
	DeQueue(Q,e1);
	cout<<e1<<endl;
	QueueTraverse(Q);
	
	return 0;
}
