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
	ElemType x;
	LNode *s,*r=L;
	for(int i=0;i<n;i++){
		cin>>x;
		s=new LNode;
		s->data=x;
		r->next=s;
		r=s;
	}
	r->next=NULL;
}
void Partition(LinkList &L,ElemType x){
	LinkList A,B;
	InitList(A);InitList(B);
	LNode *r=A,*t=B;
	LNode *p=L->next;
	while(p){
		if(p->data<x){
			r->next=p;
			r=p;
		}else{
			t->next=p;
			t=p;
		}
		p=p->next;
	}
	t->next=NULL;
	r->next=B->next;
	L->next=A->next;
	delete A;
	delete B;
}
void PrintList(LinkList L){
	LNode *p=L->next;
	if(!L->next){
		cout<<"Á´±íÎª¿Õ"<<endl;
	}
	while(p){
		cout<<p->data<<" ";
		p=p->next;
	}
	cout<<endl;
}
int main(){
	int n;
	scanf("%d",&n);
	LinkList L;
	ListTailInsert(L,n);
	ElemType x;
	scanf("%d",&x);
	Partition(L,x);
	PrintList(L);
	return 0;
}
