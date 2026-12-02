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
		s=new LNode;
		cin>>x;
		s->data=x;
		s->next=NULL;
		r->next=s;
		r=s;
	}
	r->next=NULL;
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
void NiZhuan(LinkList &L){
	LNode *p=L->next,*nextp;
	L->next=NULL;
	while(p){
		nextp=p->next;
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
	NiZhuan(L);
	PrintList(L);
	return 0;
}
