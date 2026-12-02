#include <iostream>
using namespace std;
#define OK 1
#define ERROR 0
#define OVWRFLOW -1
typedef int SElemType;
typedef int ElemType;
typedef int Status;
typedef struct StackNode{
	ElemType data;
	struct StackNode *next;
}StackNode,*LinkStack;
Status InitStack(LinkStack &S){
	S=NULL;
	return OK;
}
Status Push(LinkStack &S,SElemType e){
	StackNode *p;
	p=new StackNode;
	p->data=e;
	p->next=S;
	S=p;
	return OK;
}
Status Pop(LinkStack &S,SElemType &e){
	if(S==NULL) return ERROR;
	e=S->data;
	StackNode *p=S;
	S=S->next;
	delete p;
	return OK;
}
SElemType GetTop(LinkStack S){
	if(S!=NULL){
		return S->data;
	}else{
		return ERROR;
	}
}
Status StackEmpty(LinkStack S){
	if(S==NULL){
		return OK;
	}else{
		return ERROR;
	}
}
void StackTraverse(LinkStack S){
	if(StackEmpty(S)){
		cout<<"Õ»Îª¿Õ"<<endl;
		return; 
	}
	StackNode *p=S;
	while(p!=NULL){
		cout<<p->data<<" ";
		p=p->next;
	}
	cout<<endl;
}
int main(){
	LinkStack S;
	InitStack(S);
	int n;
	SElemType x,e;
	cin>>n;
	for(int i=0;i<n;i++){
		cin>>x;
		Push(S,x);
	} 
	StackTraverse(S);
	Pop(S,e);
	StackTraverse(S);
	cout<<e<<endl;
	SElemType top=GetTop(S);
	cout<<top<<endl;
	return 0;
}
