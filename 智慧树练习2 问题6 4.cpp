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

//第4题 求A-B差集，c保存元素个数
void ChaJi(LinkList &A,LinkList &B,int &c){
	LNode *p = A->next;
	LNode *q = B->next;
	A->next = NULL;
	LNode *tail = A;
	LNode *del;
	c = 0;
	while(p && q){
		if(p->data < q->data){
			tail->next = p;
			tail = p;
			p = p->next;
			tail->next = NULL;
			c++;
		}
		else if(p->data > q->data){
			q = q->next;
		}
		else{
			del = p;
			p = p->next;
			delete del;
			q = q->next;
		}
	}
	while(p){
		tail->next = p;
		tail = p;
		p = p->next;
		tail->next = NULL;
		c++;
	}
	delete B;
}

void PrintList(LinkList L){
	if(!L->next){
		cout<<"链表为空"<<endl;
		return;
	}
	LNode *p=L->next;
	while(p){
		cout<<p->data<<" ";
		p=p->next;
	}
	cout<<endl;
}

int main(){
	int m,n,c=0;
	scanf("%d%d",&m,&n);
	LinkList A,B;
	ListTailInsert(A,m);
	ListTailInsert(B,n);
	ChaJi(A,B,c);
	PrintList(A);
	cout<<c<<endl;
	return 0;
}

