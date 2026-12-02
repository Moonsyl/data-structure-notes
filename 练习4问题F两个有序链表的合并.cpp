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
	int n,m;
	LinkList A,B,C;
	cin>>n;
	List_TailInsert(A,n);
	cin>>m;
	List_TailInsert(B,m);
	InitList(C);
	LNode *t1=A->next;
	LNode *t2=B->next;
	LNode *t3=C;
	while(t1&&t2){
		if(t1->data<=t2->data){
			t3->next=t1;
			t3=t1;
			t1=t1->next; 
		}else{
			t3->next=t2;
			t3=t2;
			t2=t2->next;
		}
	}
	if(t1 != NULL)
		t3->next = t1;
	else
		t3->next = t2;
	LNode *p = C->next;
	while(p != NULL){
		cout<<p->data<<" ";
		p = p->next;
	}
	return 0;
}
