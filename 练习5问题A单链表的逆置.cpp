#include <iostream>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -1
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
void ListReverse(LinkList &L){
	LNode *p=L->next;
	L->next=NULL;
	while(p){
		LNode *nextp=p->next;
		p->next=L->next;
		L->next=p;
		p=nextp;
	} 
}
int main(){
	int n;
	scanf("%d",&n);
	LinkList L;
	ListTailInsert(L,n);
	PrintList(L);
	ListReverse(L);
	PrintList(L);
	return 0;
}
