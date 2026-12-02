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
	LNode *r,*s=L;
	ElemType e;
	for(int i=0;i<n;i++){
		cin>>e;
		r=new LNode;
		r->data=e;
		r->next=NULL;
		s->next=r;
		s=r;
	}
	return OK;
}
Status ListInsert(LinkList &L,int i,ElemType e){
	if(i<1) return ERROR;
	int j=0;
	LNode *p=L,*q;
	while(p&&j<i-1){
		p=p->next;
		j++;
	}
	if(!p||j>i-1) return ERROR;
	q=new LNode;
	q->data=e;
	q->next=p->next;
	p->next=q;
	return OK;
} 
Status ListDelete(LinkList &L,int i,ElemType &e){
	int j=0;
	LNode *p=L,*q;
	while(p->next&&j<i-1){
		p=p->next;
		j++;
	}
	if(!p->next||j>i-1) return ERROR;
	q=p->next;
	e=q->data;
	p->next=q->next;
	delete q;
	return OK;
}
void ListPrint(LinkList L){
	LNode *p = L->next;
	while(p){
		cout << p->data << " ";
		p = p->next;
	}
	cout << endl;
}

// 可选：销毁链表，防止内存泄漏
void DestroyList(LinkList &L){
	LNode *p,*q;
	p = L;
	while(p){
		q = p;
		p = p->next;
		delete q;
	}
	L = NULL;
}
int main(){
	LinkList L;
	// 尾插3个元素：1 2 3
	ListTailInsert(L,3);
	ListPrint(L);
	
	ListInsert(L,2,99);
	ListPrint(L);
	
	ElemType x;
	ListDelete(L,2,x);
	cout << "被删元素：" << x << endl;
	ListPrint(L);
	
	DestroyList(L);
	return 0;
}
