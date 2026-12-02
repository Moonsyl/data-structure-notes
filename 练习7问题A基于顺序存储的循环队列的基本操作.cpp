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
	if((Q.rear+1+MAXSIZE)%MAXSIZE==Q.front) return OK;
	Q.base[Q.rear]=e;
	Q.rear=(Q.rear+1)%MAXSIZE;
	return OK;
}
Status DeQueue(SqQueue &Q,QElemType &e){
	if(Q.rear==Q.front) return OK;
	e=Q.base[Q.front];
	Q.front=(Q.front+1)%MAXSIZE;
	return OK;
}
Status QueueEmpty(SqQueue Q){
	if(Q.rear==Q.front) return OK;
	return ERROR;
}
int main(){
	int n,m;
	QElemType e,e1;
	SqQueue Q;
	cin>>n>>m;
	InitQueue(Q);
	for(int i=0;i<n;i++){
		cin>>e;
		EnQueue(Q,e);
	} 
	for(int i=0;i<m;i++){
		if(!QueueEmpty(Q)) {
			DeQueue(Q,e1);
		    cout<<e1<<" ";
		}else{
			break;
		}
		
	}
	cout<<endl;
	if(QueueEmpty(Q)){
		cout<<0;
	}else{
		cout<<1;
	}
	return 0;
}
