#include <iostream>
#define OK 1
#define ERROR 0
#define OVERFLOW -2
using namespace std;
typedef int Status;
typedef int ElemType;
typedef struct LNode{
	ElemType data;
	LNode *next;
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
		cin>>x;
		s=new LNode;
		s->data=x;
		r->next=s;
		r=s;
	}
	r->next=NULL;
	return;
}
void PrintList(LinkList L){
	LNode *p=L->next;
	if(p==NULL){
		cout<<"Á´±íÎª¿Õ"<<endl;
		return;
	}
	while(p){
		cout<<p->data<<" ";
		p=p->next;
	}
	cout<<endl;
}
void Delete(LinkList &L){
	if(L->next==NULL) return;
	LNode *pre=L->next,*p=pre->next;
	while(p!=NULL){
	if(p->data==pre->data){
		LNode *s=p;
		p=p->next;
		delete s; 
	}
	else{
		pre->next=p;
		pre=p;
		p=p->next;
	}
	}
	pre->next=NULL;
} 
int main(){
	LinkList L;
	int n;
	scanf("%d",&n);
	ListTailInsert(L,n);
	Delete(L);
	PrintList(L);
	return 0;
}
