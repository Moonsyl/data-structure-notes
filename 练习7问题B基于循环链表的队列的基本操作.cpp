#include <iostream>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -1
typedef int QElemType;
typedef int Status;
typedef struct QNode{
	QElemType data;
	struct QNode *next;
}QNode,*QueuePtr;
typedef struct{
	QueuePtr rear;
}LinkQueue;
Status InitQueue(LinkQueue &Q){
	Q.rear=new QNode;
	Q.rear->next=Q.rear;
	return OK;
}
Status EnQueue(LinkQueue &Q,QElemType e){
	QNode *p;
	p=new QNode;
	p->data=e;
	p->next=Q.rear->next;
	Q.rear->next=p;
	Q.rear=p;
	return OK;
}
Status DeQueue(LinkQueue &Q,QElemType &e){
	QNode *p=Q.rear->next->next;
	e=p->data;
	Q.rear->next->next=p->next;
	if(p==Q.rear)
	    Q.rear=Q.rear->next;
	delete p;
	return OK;
}
Status QueueEmpty(LinkQueue Q){
	if(Q.rear->next==Q.rear){
		return OK;
	}else{
		return ERROR;
	}
}
int main(){
	int n,m;
	QElemType e,e1;
	LinkQueue Q;
	InitQueue(Q);
	cin>>n>>m;
	for(int i=0;i<n;i++){
		cin>>e;
		EnQueue(Q,e);
	}
	for(int i=0;i<m;i++){
		if(!QueueEmpty(Q)){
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
