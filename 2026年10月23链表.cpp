#include <iostream>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -1 
typedef int ElemType;
typedef int Status;
typedef struct LNode{
	ElemType data;
	struct LNode *next;
}LNode,*LinkList;
Status InitList(LinkList &L){
	L=new LNode;
	if(!L) exit(OVERFLOW);
	L->next=NULL;
	return OK;
}
Status ListHeadInsert(LinkList &L,int n){
	InitList(L);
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
	InitList(L);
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
	while(p&&j<i-1){
		p=p->next;
		j++;
	}
	if(!p||j!=i-1) return ERROR;
	q=new LNode;
	q->data=e;
	q->next=p->next;
	p->next=q;
	return OK;
}
Status ListDelete(LinkList &L,int i,ElemType &e){
	LNode *p=L,*q;
	int j=0;
	while(p->next&&j<i-1){
		p=p->next;
		j++;
	}
	if(!p->next||j!=i-1||i<1) return ERROR;
	q=p->next;
	e=q->data;
	p->next=q->next;
	delete q;
	return OK;
}
void PrintList(LinkList L){
	LNode *p=L->next;
	while(p){
		cout<<p->data<<" ";
		p=p->next;
	}
	cout<<endl;
}
int main(){
	int n;
	cin>>n;
	LinkList L1,L2;
	ListHeadInsert(L1,n);
	ListTailInsert(L2,n);
	PrintList(L1);
	PrintList(L2);
	ListInsert(L1,6,99);
	ListInsert(L2,1,99);
	PrintList(L1);
	PrintList(L2);
	ElemType e1,e2;
	ListDelete(L1,1,e1);
	PrintList(L1);
	cout<<e1<<endl;
	ListDelete(L2,5,e2);
	PrintList(L2);
	cout<<e2<<endl;
	
	return 0;
}
