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
	LNode *r;
	ElemType e;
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
	LNode *r,*s=L;
	ElemType e;
	for(int i=0;i<n;i++){
		cin>>e;
		r=new LNode;
		r->data=e;
		r->next=NULL;
		s->next=r;
		s=r;
	}
	return OK;
}
Status ListInsert(LinkList &L,int i,ElemType e){
	int j=0;
	LNode *p=L,*q;
	while(j<i-1&&p){
		p=p->next;
		j++;
	}
	if(!p) return ERROR;
	q=new LNode;
	q->data=e;
	q->next=p->next;
	p->next=q;
	return OK;
}
Status ListDelete(LinkList &L,int i,ElemType &e){
	if(i<1) return ERROR;
	int j=0;
	LNode *p=L,*q;
	while(j<i-1&&p){
		p=p->next;
		j++;
	}
	if(!p||!(p->next)) return ERROR;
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
Status ListDelete1(LinkList &L,ElemType min,ElemType max){
	if(min>=max||L->next==NULL) return ERROR;
	LNode *pre=L;
	LNode *p=L->next;
	while(p!=NULL&&p->data<min){
		pre=p;
		p=p->next;
	}
	if(p==NULL||p->data>max) return ERROR;
	while(p!=NULL&&p->data<=max){
		pre->next=p->next;
		delete p;
		p=pre->next;
	}
	return OK;
}
void DestroyList(LinkList &L){
	while(L!=NULL){
		LinkList p=L;
		L=L->next;
		delete p;
	}
}
int main(){
	int n;
	LinkList L;
	cin>>n;
	ListHeadInsert(L,n);
	PrintList(L);
	ListInsert(L,4,100);
	PrintList(L);
	return 0;
}
