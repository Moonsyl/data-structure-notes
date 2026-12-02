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
void ListTailInsert(LinkList &L,int n){
	InitList(L);
	LNode *s,*r=L;
	ElemType x;
	for(int i=0;i<n;i++){
		s=new LNode;
		cin>>x;
		s->data=x;
		s->next=NULL;
		r->next=s;
		r=s;
	}
	r->next=NULL;
}
void HeBing(LinkList &A,LinkList &B){
	LNode *p=A->next,*q=B->next,*r;
	A->next=NULL;
	B->next=NULL;
	while(p&&q){
		if(p->data<q->data){
			r=p;
			p=p->next;
			r->next=A->next;
			A->next=r; 
		}
		else if(p->data>q->data){
			r=q;
			q=q->next;
			r->next=A->next;
			A->next=r;
		}
		else{
			r=q;
			q=q->next;
			r->next=A->next;
			A->next=r;
			p=p->next;
		}
	}
	while(p){
		r=p;
		p=p->next;
		r->next=A->next;
		A->next=r; 
	}
	while(q){
		r=q;
		q=q->next;
		r->next=A->next;
		A->next=r;
	}
	delete B;
}
void PrintList(LinkList L){
	if(!L->next){
		cout<<"Á´±íÎª¿Õ"<<endl;
		return;
	}
	LNode *p=L->next;
	while(p){
		cout<<p->data<<" ";
		p=p->next;
	}
	cout<<endl;
}
int main(){
	int n,m;
	scanf("%d%d",&n,&m);
	LinkList A,B;
	ListTailInsert(A,n);
	ListTailInsert(B,m);
	HeBing(A,B);
	PrintList(A);
	return 0;
}
