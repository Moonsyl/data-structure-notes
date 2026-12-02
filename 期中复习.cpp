#include <iostream>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -2
#define MAXSIZE 100
typedef int ElemType;
typedef int QElemType;
typedef int SElemType;
typedef int Status;
typedef struct{
	ElemType *elem;
	int length;
}SqList;
typedef struct LNode{
	ElemType data;
	struct LNode *next;
}LNode,*LinkList;
typedef struct{
	SElemType *top;
	SElemType *base;
	int stacksize;
}SqStack;
typedef struct{
	int front,rear;
	QElemType *base;
}SqQueue;
Status InitSqList(SqList &L){
	L.elem=new ElemType[MAXSIZE];
	if(!L.elem) exit(OVERFLOW);
	L.length=0;
	return OK;
}
Status InitLinkList(LinkList &L){
	L=new LNode;
	if(!L) exit(OVERFLOW);
	L->next=NULL;
	return OK;
}
Status InitStack(SqStack &S){
	S.base=new SElemType[MAXSIZE];
	if(!S.base) exit(OVERFLOW);
	S.top=S.base;
	S.stacksize=MAXSIZE;
	return OK;
}
Status InitQueue(SqQueue &Q){
	Q.base=new QElemType[MAXSIZE];
	if(!Q.base) exit(OVERFLOW);
	Q.front=Q.rear=0;
	return OK;
}
Status SqListInsert(SqList &L,int i,ElemType e){
	if(i<1||i>L.length+1) return ERROR;
	if(L.length==MAXSIZE) return ERROR;
	for(int j=L.length-1;j>=i-1;j--){
		L.elem[j+1]=L.elem[j];
	}
	L.elem[i-1]=e;
	L.length++;
	return OK;
}
Status SqListDelete(SqList &L,int i,ElemType &e){
	if(i<1||i>L.length) return ERROR;
	if(L.length==0) return ERROR;
	e=L.elem[i-1];
	for(int j=i;j<L.length;j++){
		L.elem[j-1]=L.elem[j];
	}
	L.length--;
	return OK;
}
Status ListHeadInsert(LinkList &L,int n){
	InitLinkList(L);
	ElemType e;
	LNode *r;
	for(int i=0;i<n;i++){
		cin>>e;
		r=new LNode;
		r->data=e;
		r->next=L->next;
		L->next=r;
	}
	return OK;
}
Status ListTailInsert(LinkList &L,int n){
	InitLinkList(L);
	ElemType e;
	LNode *r,*s=L;
	for(int i=0;i<n;i++){
		cin>>e;
		r=new LNode;
		r->data=e;
		r->next=s->next;
		s->next=r;
		s=r;
	}
	s->next=NULL;
	return OK;
}
Status ListInsert(LinkList &L,int i,ElemType e){
	LNode *p=L,*q;
	int j=0;
	while(j<i-1&&p){
		p=p->next;
		j++;
	}
	if(j!=i-1||!p) return ERROR;
	q=new LNode;
	q->data=e;
	q->next=p->next;
	p->next=q;
	return OK;
}
Status ListDelete(LinkList &L,int i,ElemType &e){
	LNode *p=L,*q;
	int j=0;
	while(j<i-1&&p->next){
		p=p->next;
		j++;
	}
	if(j!=i-1||!p->next) return ERROR;
	q=p->next;
	e=q->data;
	p->next=q->next;
	delete q;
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
Status GetTop(SqStack &S,SElemType &e){
	if(S.top==S.base) return ERROR;
	e=*(S.top-1);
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
