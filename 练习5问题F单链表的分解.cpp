#include <iostream>
using namespace std;
#define OK 1
#define ERROR -1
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
		cin>>x;
		s=new LNode;
		s->data=x;
		r->next=s;
		r=s;
	}
	r->next=NULL;
}
void FenLei(LinkList &A,LinkList &B,LinkList &C){
	InitList(B);InitList(C);
	LNode *p=A->next,*b=B,*c=C;
	LNode *nextp;
	while(p){
		nextp = p->next;
		if(p->data<0){
			b->next=p;
			b=p; 
		}
		else if(p->data>0){
			c->next=p;
			c=p;
		}
		p=nextp;
	}
	b->next=NULL;
	c->next=NULL;
}
void PrintList(LinkList L){
	LNode *p=L->next;
	if(!p){
		cout<<" "<<endl;
		return;
	}
	cout<<p->data;
	p=p->next;
	while(p){
		cout<<" "<<p->data;
		p=p->next;
	}
	cout<<endl;
}
int main(){
	int n;
	cin>>n; 
	LinkList A,B,C;
	ListTailInsert(A,n);
	FenLei(A,B,C);
	PrintList(B);
	PrintList(C);
	return 0;
}

