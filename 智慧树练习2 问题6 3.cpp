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
	LNode *r,*s=L;
	ElemType x;
	for(int i=0;i<n;i++){
		cin>>x;
		r=new LNode;
		r->data=x;
		s->next=r;
		s=r;
	}
	s->next=NULL;
}

void JiaoJI(LinkList &A,LinkList &B){
	LNode *p = A->next;
	LNode *q = B->next;
	A->next = NULL;
	LNode *r = A;
	LNode *del;

	while(p != NULL && q != NULL){
		if(p->data < q->data){
			del = p;
			p = p->next;
			delete del;
		}
		else if(p->data > q->data){
			q = q->next;
		}
		else{
			r->next = p;
			r = p;
			p = p->next;
			q = q->next;
			r->next = NULL;
		}
	}
	while(p != NULL){
		del = p;
		p = p->next;
		delete del;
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
	LinkList A,B;
	scanf("%d%d",&n,&m);
	ListTailInsert(A,n);
	ListTailInsert(B,m);
	JiaoJI(A,B);
	PrintList(A);
	return 0;
}

