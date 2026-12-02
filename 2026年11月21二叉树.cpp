#include <iostream>
using namespace std;
typedef char TElemType;
typedef struct BiTNode{
	TElemType data;
	struct BiTNode *lchild,*rchild;
}BiTNode,*BiTree;
void CreateBiTree(BiTree &T){
	char ch;
	cin>>ch; 
	if(ch=='#') T=NULL;
	else{
		T=new BiTNode;
		T->data=ch;
		CreateBiTree(T->lchild);
		CreateBiTree(T->rchild);
	}
}
void PreOrder(BiTree T){
	if(T==NULL) return;
	cout<<T->data;
	PreOrder(T->lchild);
	PreOrder(T->rchild);
}
void InOrder(BiTree T){
	if(T==NULL) return;
	InOrder(T->lchild);
	cout<<T->data;
	InOrder(T->rchild);
}
void PosOrder(BiTree T){
	if(T==NULL) return;
	PosOrder(T->lchild);
	PosOrder(T->rchild);
	cout<<T->data;
}
int main(){
	BiTree T;
	CreateBiTree(T);
	PreOrder(T);
	cout<<endl;
	InOrder(T);
	cout<<endl;
	PosOrder(T);
	cout<<endl;
	return 0;
}
