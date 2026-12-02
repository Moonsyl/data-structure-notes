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
Status Select(LinkList L,ElemType &e,int k){
	LNode *s=L->next;
	int len=0;
	while(s){
		len++;
		s=s->next;
	}
	if(k<1||k>len){
		return ERROR;
	}
	int p=len-k+1;
	LNode *q=L->next;
	int count=1;
	e=q->data;
	while(q){
		q=q->next;
		count++;
		if(count==p){
			e=q->data;
			break;
		} 
	}
	return OK;
}
int main(){
	int n,k;
	ElemType e;
	scanf("%d",&n);
	LinkList L;
	ListTailInsert(L,n);
	scanf("%d",&k);
	Select(L,e,k);
	cout<<e<<endl;
	return 0;
}
