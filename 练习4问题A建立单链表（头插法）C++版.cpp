#include <iostream>
using namespace std;
#define OK 1
#define OVERFLOW -1
#define ERROR 0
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
Status ListHeadInsert(LinkList &L,int n){
	InitList(L);
	ElemType x;
	LNode *r;
	for(int i=0;i<n;i++){
		r=new LNode;
		cin>>x;
		r->data=x;
		r->next=L->next;
		L->next=r;
	}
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
	ListHeadInsert(L,n);
	PrintList(L);
	return 0;
}
