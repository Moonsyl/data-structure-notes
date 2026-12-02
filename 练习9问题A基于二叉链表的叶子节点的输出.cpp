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
void LeafCout(BiTree T){
	if(T==NULL) return;
	else if(!T->lchild&&!T->rchild) cout<<T->data<<" ";
	LeafCout(T->lchild);
	LeafCout(T->rchild);
}
int main(){
	BiTree T;
	CreateBiTree(T);
	LeafCout(T);
	cout<<endl;
	return 0;
}
