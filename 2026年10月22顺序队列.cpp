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
Status QueueEmpty(SqQueue Q){
	if(Q.front==Q.rear) return OK;
	return ERROR;
}
int QueueLength(SqQueue Q){
	return (Q.rear-Q.front+MAXSIZE)%MAXSIZE;
}
Status QueueFull(SqQueue Q){
	if((Q.rear+1)%MAXSIZE==Q.front) return OK;
	return ERROR;
}
Status GetFront(SqQueue Q,QElemType &e){
	if(QueueEmpty(Q)) return ERROR;
	e=Q.base[Q.front];
	return OK;
}
void QueueTraverse(SqQueue Q){
	if(QueueEmpty(Q)){
		cout<<"╤сапн╙©у"<<endl;
		return;
	}
	int p=Q.front;
	while(p!=Q.rear){
		cout<<Q.base[p]<<" ";
		p=(p+1)%MAXSIZE;
	}
	cout<<endl;
}
void DestoryQueue(SqQueue &Q){
	delete[] Q.base;
	Q.base=NULL;
	Q.front=Q.rear=0;
}
int main(){
	int n;
	SqQueue Q;
	InitQueue(Q);
	QElemType e;
	cin>>n;
	for(int i=0;i<n;i++){
		cin>>e;
		EnQueue(Q,e);
	}
	QueueTraverse(Q);
	QElemType front_e,e1,e2;
	GetFront(Q,front_e);
	cout<<front_e<<endl;
	DeQueue(Q,e1);
	QueueTraverse(Q);
	cout<<e1<<endl;
	DeQueue(Q,e2);
	QueueTraverse(Q);
	cout<<e2<<endl;
	return 0;
}
