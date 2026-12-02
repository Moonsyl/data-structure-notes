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
Status ListTailInsert(LinkList &L,int n){
	InitList(L);
	ElemType x;
	LNode *r,*s=L;
	for(int i=0;i<n;i++){
		cin>>x;
		r=new LNode;
		r->data=x;
		s->next=r;
		s=r;
	}
	s->next=NULL;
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
	int n;
	LinkList L;
	cin>>n;
	ListTailInsert(L,n);
	PrintList(L);
	return 0;
}
