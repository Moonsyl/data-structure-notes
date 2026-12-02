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
LNode* FindCommonNode(LinkList A,LinkList B){
	LNode *p=A->next,*q=B->next;
	int m=0,n=0;
	while(p){
		m++;
		p=p->next;
	}
	while(q){
		n++;
		q=q->next;
	}
	p=A->next;q=B->next;
	if(m>n){
		for(int i=0;i<m-n;i++) p=p->next;
	}else{
		for(int i=0;i<n-m;i++) q=q->next;
	}
	while(p&&q){
		if(p==q) return p;
		p=p->next;
		q=q->next;
	}
	return NULL;
}
int main(){
	int n,m;
	scanf("%d%d",&n,&m);
	LinkList A,B;
	ListTailInsert(A,n);
	ListTailInsert(B,m);
	LNode *p=FindCommonNode(A,B);
    if(p == NULL)
		cout<<"无公共结点"<<endl;
	else
		cout << p << endl; //打印第一个公共结点的内存地址
	return 0; 
}
/*
只是结点里 data 数值一样，
但结点是两块完全独立 new 出来的内存，
指针地址不相等
*/
