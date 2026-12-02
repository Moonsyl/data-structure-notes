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
	LNode *p=L->next;
	if(!p){
	cout<<-1<<endl;
	return;	
	}
	cout << p->data;
	p = p->next;
	while(p){
		cout << " " << p->data;
		p = p->next;
	}
	cout<<endl;
}
Status DeleteRange(LinkList &L,ElemType min,ElemType max){
	int count1=0,count2=0;
	if(min >= max)
		return ERROR;
	LNode *p=L->next;
	L->next=NULL;
	LNode *r=L;
	while(p){
		count1++;
		LNode *nextp=p->next;
		if(p->data<min||p->data>max){
			r->next=p;
			r=p;
			count2++;
		}else{
			delete p;
		}
		p=nextp;
	}
	r->next=NULL;
	if(count1==count2) return ERROR;
	return OK;
}
int main(){
	int n;
	ElemType min,max;
	LinkList L;
	int flag;
	cin>>n;
	ListTailInsert(L,n);
	cin>>min>>max;
	if(n == 0){
		cout<<-1<<endl;
		return 0;
	}
	flag=DeleteRange(L,min,max);
	if(flag == ERROR){
		cout<<-1<<endl;
	}else{
		PrintList(L);
	}
	return 0;
}

