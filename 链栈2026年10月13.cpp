#include <iostream>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -1
typedef int ElemType;
typedef int SElemType;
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
	if(S!=NULL)
	 return S->data;
	else
	 return ERROR;
}

// 判断栈空
Status StackEmpty(LinkStack S){
	if(S == NULL)
		return OK;
	else
		return ERROR;
}

// 遍历打印链栈：栈顶 → 栈底
void StackTraverse(LinkStack S){
	if(StackEmpty(S)){
		cout<<"栈为空"<<endl;
		return;
	}
	StackNode *p = S;
	while(p != NULL){
		cout << p->data << " ";
		p = p->next;
	}
	cout << endl;
}

int main(){
	LinkStack S;
	InitStack(S);
	int n,x,e;
	cin >> n;
	for(int i = 0; i < n; i++){
		cin >> x;
		Push(S,x);
	}
	cout<<"栈内元素(栈顶→栈底): ";
	StackTraverse(S);
	
	Pop(S,e);
	cout<<"出栈元素："<<e<<endl;
	cout<<"出栈后栈内元素：";
	StackTraverse(S);
	
	SElemType topVal=GetTop(S);
	cout<<"当前栈顶元素："<<topVal<<endl;
	return 0;
}

