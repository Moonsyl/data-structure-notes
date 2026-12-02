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
		r->next=s;
		r=s;
	}
	r->next=NULL;
}
void PrintList(LinkList L){
	LNode *p=L->next;
	if(p==NULL){
		cout<<"链表为空"<<endl;
		return;
	}
	while(p){
		cout<<p->data<<" ";
		p=p->next;
	}
	cout<<endl;
}
void Slip(LinkList A,LinkList &B,LinkList &C){
	LNode *q=A->next;
	LNode *b=B,*c=C;
	int count=1;
	while(q!=NULL){
		if(count%2==0){
			c->next=q;
			c=q;
			//q=q->next;
			//count++;
		}
		else{
			b->next=q;
			b=q;
			//q=q->next;
			//count++;
		}
		q=q->next;
		count++;
		//这样更精简 
	}
	c->next=NULL;
	b->next=NULL;
}
int main(){
	int n;
	scanf("%d",&n);
	LinkList A,B,C;
	ListTailInsert(A,n);
	InitList(B);InitList(C);
	Slip(A,B,C);
	PrintList(B);
	PrintList(C);
	return 0;
}
