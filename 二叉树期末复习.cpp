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
	if(T){
		cout<<T->data;
		PreOrder(T->lchild);
		PreOrder(T->rchild);
	}
}
void InOrder(BiTree T){
	if(T){
		InOrder(T->lchild);
		cout<<T->data;
		InOrder(T->rchild);
	}
}
void PostOrder(BiTree T){
	if(T){
		PostOrder(T->lchild);
		PostOrder(T->rchild);
		cout<<T->data;
	}
}
int NodeCount(BiTree T){
	if(T==NULL) return 0;
	return NodeCount(T->lchild)+NodeCount(T->rchild)+1;
}
void NodeCount1(BiTree T,int &count0,int &count1,int &count2){
	if(T==NULL) return;
	else if(T->lchild&&T->rchild) count2++;
	else if(!T->lchild&&!T->rchild) count0++;
	else count1++;
	NodeCount1(T->lchild,count0,count1,count2);
	NodeCount1(T->rchild,count0,count1,count2);
}
int Height(BiTree T){
	if(T==NULL) return 0;
	else return Height(T->lchild)>Height(T->rchild)?Height(T->lchild)+1:Height(T->rchild)+1;
}
BiTNode* SearchNode(BiTree T,TElemType x){
	if(!T) return NULL;
	if(T->data==x) return T;
	BiTNode *p;
	p=SearchNode(T->lchild,x);
	if(p) return p;
	return SearchNode(T->rchild,x);
}
int Level(BiTree T,TElemType x,int dep){
	if(!T) return 0;
	if(T->data==x) return dep;
	int l=Level(T->lchild,x,dep+1);
	if(l) return l;
	return Level(T->rchild,x,dep+1);
}
void leafCount(BiTree T, int &num){
	if(T==NULL) return;
	if(!T->lchild&&!T->rchild){
		cout<<T->data<<" ";
		num++;
	}
	leafCount(T->lchild, num);
	leafCount(T->rchild, num);
}
int main(){
	int count0=0,count1=0,count2=0;
	int leafNum=0;
	BiTree T;
	CreateBiTree(T);
	PreOrder(T);
	cout<<endl;
	InOrder(T);
	cout<<endl;
	PostOrder(T);
	cout<<endl;
	NodeCount1(T,count0,count1,count2);
	cout<<NodeCount(T)<<endl;
	cout<<count0<<" "<<count1<<" "<<count2<<endl;
	cout<<Height(T)<<endl;
	leafCount(T,leafNum);
	cout<<"\n叶子结点数量："<<leafNum<<endl;
	return 0;
}

