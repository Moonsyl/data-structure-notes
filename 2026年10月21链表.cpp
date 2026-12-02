#include <iostream>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -1
typedef int ElemType;
typedef int Status;
typedef struct LNode{
	struct LNode *next;
	ElemType data;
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
		s->next=r;
		s=r;
	}
	s->next=NULL;
	return OK;
}
Status ListInsert(LinkList &L,int i,ElemType e){
	LNode *r=L,*s;
	int j=0;
	while(j<i-1&&r){
		r=r->next;
		j++;
	}
	if(!r||j>i-1||i<1) return ERROR;
	s=new LNode;
	s->data=e;
	s->next=r->next;
	r->next=s;
	return OK;
}
Status ListDelete(LinkList &L,int i,ElemType &e){
	LNode *r=L,*p,*q;
	int j=0;
	while(j<i-1&&r->next){
		r=r->next;
		j++;
	}
	if(j>i-1||i<1||!r->next) return ERROR;
	p=new LNode;
	p=r->next;
	e=p->data;
	r->next=p->next;
	delete p;
	return OK;
}
LNode *LocateElem(LinkList L,ElemType e){
	LNode *p=L->next;
	while(p&&p->data!=e){
		p=p->next;
	}
	return p;
}
Status GetElem(LinkList L,int i,ElemType &e){
	LNode *p=L->next;
	int j=1;
	while(p&&j<i){
		p=p->next;
		j++;
	}
	if(!p||j>i) return ERROR;
	e=p->data;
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
	LinkList L1,L2;
	cin>>n;
	ListHeadInsert(L1,n);
	ListTailInsert(L2,n);
	PrintList(L1);
	PrintList(L2);
	ListInsert(L1,2,99);
	ListInsert(L2,1,29);
	PrintList(L1);
	PrintList(L2);
	ElemType e1,e2;
	ListDelete(L1,1,e1);
	ListDelete(L2,1,e2);
	PrintList(L1);
	cout<<e1<<endl;
	PrintList(L2);
	cout<<e2<<endl;
	return 0;
}
