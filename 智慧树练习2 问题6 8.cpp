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
void Delete(LinkList &L,ElemType mink,ElemType maxk){
	LNode *p=L;
	LNode *q;
	while(p->next){
		q=p->next;
		if(q->data>mink&&q->data<maxk){
			p->next=q->next;
			delete q;
			
		}
		else{
			p=p->next;
		}
	}
}
int main(){
	int n;
	ElemType mink,maxk;
	scanf("%d%d%d",&n,&mink,&maxk);
	LinkList L;
	ListTailInsert(L,n);
	Delete(L,mink,maxk);
	PrintList(L);
	return 0;
}
