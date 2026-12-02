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
//初始化 
Status InitList(LinkList &L){
	L=new LNode;
	if(!L) exit(OVERFLOW);
	L->next=NULL;
	return OK;
}
//头插法 
Status ListHeadInsert(LinkList &L,int n){
	InitList(L);
	LNode *r;
	ElemType x;
	for(int i=0;i<n;i++){
		cin>>x;
		r=new LNode;
		r->data=x;
		r->next=L->next;
		L->next=r;
	}
	return OK;
}
//尾插法 
Status ListTailInsert(LinkList &L,int n){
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
	return OK;
}
//插入 
Status ListInsert(LinkList &L,int i,ElemType e){
	int j=0;
	LNode *p=L,*r;
	while(p&&j<i-1){
		p=p->next;
		j++;
	}
	if(!p||i<1) return ERROR;//位置非法 
	r=new LNode;
	r->data=e;
	r->next=p->next;
	p->next=r;
	return OK;
}
//删除 
Status ListDelete(LinkList &L,int i,ElemType &e){
	int j=0;
	LNode *p=L;
	while(p->next&&j<i-1){
		p=p->next;
		j++;
	}
	/*while(p&&j<i-1){
		p=p->next;
		j++;
	} */
	if(!p->next||j>i-1|| i<1){
		return ERROR;
	}
	LNode *q=p->next;
	e=q->data;
	p->next=q->next;
	delete q;
	return OK;
}
//查找 
LNode *LocateElem(LinkList L,ElemType e){
	LNode *p=L->next;
	while(p&&p->data!=e){
		p=p->next;
	}
	return p;
}
/*int LocateElem(LinkList L,ElemType e){
	int j=1;
	LNode *p=L->next;
	while(p){
		if(p->data==e){
			return j;
		}
		p=p->next;
		j++;
	}
	return 0;
}*/
//取值 
Status GetElem(LinkList L,int i,ElemType &e){
	LNode *p=L->next;
	int j=1;
	while(p&&j<i){
		p=p->next;
		j++;
	}
	if(!p||j>i) return ERROR;
	e=p->data;
	/*int j=0;
	LNode *p=L;
	while(p&&j<i){
		p=p->next;
		j++;自己写的有错误 
	}
	e=p->data;*/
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
	LinkList L;
	int e;
	cout<<"尾插4个元素：1 2 3 4"<<endl;
	ListTailInsert(L,4);
	PrintList(L);
	
	cout<<"在第2位插入99："<<endl;
	ListInsert(L,2,99);
	PrintList(L);
	
	cout<<"删除第3位："<<endl;
	ListDelete(L,3,e);
	cout<<"被删元素="<<e<<endl;
	PrintList(L);
	
	GetElem(L,2,e);
	cout<<"第2个元素："<<e<<endl;
	
	LNode *s = LocateElem(L,99);
	if(s) cout<<"找到99"<<endl;
	else cout<<"未找到"<<endl;
	
	
	return 0;
}

