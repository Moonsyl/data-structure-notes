#include <iostream>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -1
#define MAXQSIZE 100
typedef int Status;
typedef int QElemType;
typedef struct{
	QElemType *base;
	int front;
	int rear;
}SqQueue;
Status InitQueue(SqQueue &Q){
	Q.base=new QElemType[MAXQSIZE];
	if(!Q.base) exit(OVERFLOW);
	Q.front=Q.rear=0;
	return OK;
} 
Status EnQueue(SqQueue &Q,QElemType e){
	if((Q.rear+1)%MAXQSIZE==Q.front) return ERROR;
	Q.base[Q.rear]=e;
	Q.rear=(Q.rear+1)%MAXQSIZE;
	return OK;
}
Status DeQueue(SqQueue &Q,QElemType &e){
	if(Q.front==Q.rear) return ERROR;
	e=Q.base[Q.front];
	Q.front=(Q.front+1)%MAXQSIZE;
	return OK;
}
Status QueueEmpty(SqQueue Q){
	if(Q.front==Q.rear)
     	return OK;
    else
        return ERROR;
}
int QueueLength(SqQueue Q){
	return (Q.rear-Q.front+MAXQSIZE)%MAXQSIZE;
}
Status QueueFull(SqQueue Q){
	if((Q.rear+1)%MAXQSIZE==Q.front){
		return OK;
	}else{
		return ERROR;
	}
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
		p=(p+1)%MAXQSIZE;
	}
	cout<<endl;
}
void DestroyQueue(SqQueue &Q){
	delete[] Q.base;
	Q.base = NULL;
	Q.front = Q.rear = 0;
}
int main(){
	SqQueue Q;
	InitQueue(Q);
	int n;
	cin>>n;
	QElemType e;
	for(int i=0;i<n;i++){
		cin>>e;
		EnQueue(Q,e);
	}
	QueueTraverse(Q);
	QElemType front_e,e1,e2;
	GetFront(Q, front_e);
	cout<<front_e<<endl;
	DeQueue(Q, e1);
	QueueTraverse(Q);
	cout<<e1<<endl;
	DeQueue(Q, e2);
	QueueTraverse(Q);
	cout<<e2<<endl;
	return 0;
}
