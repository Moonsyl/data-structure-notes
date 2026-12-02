#include <iostream>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -1
typedef int Status;
typedef int ElemType;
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
Status ListHeadInsert(LinkList &L,int n){
	InitList(L);
	LNode *r;
	ElemType e;
	for(int i=0;i<n;i++){
		cin>>e;
		r=new LNode;
		r->data=e;
		r->next=L->next;
		L->next=r;
	}
	return OK;
}
Status ListTailInsert(LinkList &L,int n){
	InitList(L);
	LNode *s,*r=L;
	ElemType e;
	for(int i=0;i<n;i++){
		cin>>e;
		s=new LNode;
		s->data=e;
		r->next=s;
		r=s;
	}
	r->next=NULL;
	return OK;
}
void PrintList(LinkList L){
	LNode *p=L->next;
	while(p){
		cout<<p->data<<" ";
		p=p->next;
	}
	cout<<endl;
}
int main(){
	LinkList L;
	cout<<"头插法，输入3个数字：";
	ListHeadInsert(L,3);
	PrintList(L);

	cout<<"尾插法，输入3个数字：";
	ListTailInsert(L,3);
	PrintList(L);
	return 0;
}
//今天就写了头插，尾插，打印2026/10/13 
