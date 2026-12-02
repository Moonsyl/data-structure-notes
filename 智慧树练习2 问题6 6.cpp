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
void PrintList(LinkList L){
	if(!L->next){
		cout<<"Á´±íÎª¿Õ"<<endl;
	}
	LNode *p=L->next;
	while(p){
		cout<<p->data<<" ";
		p=p->next;
	}
	cout<<endl;
}
void SearchMax(LinkList L,ElemType &max){
	if(!L->next) return;
	LNode *p=L->next;
	max=p->data;
	while(p){
		if(p->data>max){
			max=p->data;
		}
		p=p->next;
	}
}
int main(){
	int n;
	ElemType max;
	scanf("%d",&n);
	LinkList L;
	ListTailInsert(L,n);
	SearchMax(L,max);
	cout<<max<<endl;
}
