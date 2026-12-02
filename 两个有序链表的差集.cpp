#include <iostream>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -2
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
void PrintList(LinkList L){
	LNode *p=L->next;
	while(p){
		cout<<p->data<<" ";
		p=p->next;
	}
	cout<<endl;
}
Status ListCha(LinkList &A,int n,LinkList &B,int m){
	ListTailInsert(A,n);ListTailInsert(B,m);
	LNode *p=A->next,*q=B->next;
	A->next=NULL;
	LNode *r=A;
	while(p&&q){
		if(p->data<q->data){
			r->next=p;
			r=p;
			p=p->next;
			r->next=NULL;
		}
		else if(p->data==q->data){
			p=p->next;
			q=q->next;
		}else if(p->data>q->data){
			q=q->next;
		}
	}
	r->next=p;
	return OK;
}
int main(){
	int n,m;
	cin>>n>>m;
	LinkList A,B;
	ListCha(A,n,B,m);
	PrintList(A);
	return 0;
}
