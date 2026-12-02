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
void HeBing(LinkList &A,LinkList &B){
	LNode *p=A->next,*q=B->next,*r=A;
	LNode *del; 
	while(p&&q){
		if(p->data>q->data){
			r->next=q;
			r=q;
			q=q->next;
		}
		else if((p->data)<(q->data)){
			r->next=p;
			r=p;
			p=p->next; 
		}
		else{
			r->next=q;
			r=q;//选一个存下，然后两个都向后走 
			q=q->next;
			del = p;
			p = p->next;
			delete del;
		}
	}
	if(p) r->next=p;
	if(q) r->next=q;
	delete B;
}
void PrintList(LinkList L){
	LNode *p=L->next;
	if(!L->next){
		cout<<"链表为空"<<endl; 
	}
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
