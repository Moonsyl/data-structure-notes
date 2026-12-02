#include <iostream>
using namespace std;
#define OK 1
#define OVERFLOW -2
typedef int ElemType;
typedef int Status;
typedef struct LNode{
	ElemType data;
	struct LNode *next;
}LNode,*LinkList;
Status InitList(LinkList &L){
	L=new LNode;
	L->next=NULL;
	return OK;
}
void Insert(LinkList &L,int i,ElemType x){
	int count=1;
	LNode *p=L;
	while(p!=NULL&&count<i){
		p=p->next;
		count++;
	}
	if(p==NULL){
		cout<<"Î»ÖÃ·Ç·¨"<<endl;
		return;
	}
	LNode *t=new LNode;
	t->data=x;
	t->next=p->next;
	p->next=t;
}
void List_TailInsert(LinkList &L,int n){
	InitList(L);
	LNode *tail=L;
	for(int i=0;i<n;i++){
		LNode *p=new LNode;
		ElemType val;
		cin>>val;
		p->data=val;
		p->next=NULL;
		tail->next=p;
		tail=p;
	}
}
int main(){
	int n,i;
	ElemType x;
	LinkList L;
	cin>>n;
	List_TailInsert(L,n);
	cin>>i;
	cin>>x;
	Insert(L,i,x);
	LNode *p=L->next;
	while(p!=NULL){
		cout<<p->data<<" ";
		p=p->next;
	}
	return 0;
}

