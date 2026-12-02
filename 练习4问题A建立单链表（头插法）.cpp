#include <stdio.h>
#define OK 1
#define OVERFLOW -2
typedef int Status;
typedef int ElemType;
typedef struct LNode{
	ElemType data;
	struct LNode *next;
}LNode,*LinkList;
Status InitList(LinkList &L){
	L=new LNode;
	L->next=NULL;
	return OK;
}
int main(){
	LinkList L;
	InitList(L);
	int n;
	ElemType x;
	scanf("%d",&n);
	for(int i=0;i<n;i++){
		scanf("%d",&x);
		LNode *s=new LNode;
		s->data=x;
		s->next=L->next;
		L->next=s;
	}
	LNode *p=L->next;
	while(p!=NULL){
		printf("%d ",p->data);
		p=p->next;
	}
	p = L;
	while(p){
		LNode *q = p;
		p = p->next;
		delete q;
	}
	return 0;
}
