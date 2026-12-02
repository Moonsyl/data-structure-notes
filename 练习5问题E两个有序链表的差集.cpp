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
void SearchUnCommon(LinkList &A,LinkList &B,int &count){
	LNode *a=A->next,*b=B->next;
	count=0;
	A->next=NULL;
	LNode *r=A; 
	for(a;a;a=a->next){
		b=B->next;
		int flag=1;
		for(b;b;b=b->next){
			if(a->data==b->data){
				flag=0;
				break;
			}
		}
		if(flag==1){
			r->next=a;
			r=a;
			count++;
		}
	}
	r->next=NULL;
}
int main(){
	int n,m,count;
	LinkList A,B;
	cin>>n;
	ListTailInsert(A,n);
	cin>>m;
	ListTailInsert(B,m);
	SearchUnCommon(A,B,count);
	if(count!=0){
		PrintList(A);
		cout<<count;
	}
	else{
		cout<<0;
	}
	return 0;
}
