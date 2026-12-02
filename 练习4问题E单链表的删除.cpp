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
Status Delete(LinkList &L,int i){
	int count=0;
	LNode *p=L;
	while(p!=NULL&&count<i-1){
		p=p->next;
		count++;
	}
	if(p==NULL || p->next == NULL){
		return OVERFLOW;
	}
	LNode *t=p->next;
	p->next=t->next;
	delete t;
	return OK;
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
	Status s;
	ElemType x;
	LinkList L;
	cin>>n;
	List_TailInsert(L,n);
	cin>>i;
	s=Delete(L,i);
	if(s==OVERFLOW){
		cout<<-1;
	}else{
		LNode *p=L->next;
	while(p!=NULL){
		cout<<p->data<<" ";
		p=p->next;
	}
	}
	return 0;
}

