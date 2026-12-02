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
Status FindMax(LinkList L,ElemType &max){
	LNode *p=L->next;
	if(p==NULL)
	  return ERROR;
	max=p->data;
	while(p){
		if(p->data>max){
			max=p->data;
		}
		p=p->next;
	}
	return OK;
}
int main(){
	int n;
	ElemType max;
	cin>>n;
	LinkList L;
	ListTailInsert(L,n);
	FindMax(L,max);
	cout<<max;
	return 0;
}
