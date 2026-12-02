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
int LengthMax(BiTree T,string &s){
	if(T==NULL) {
		s="";
		return 0;
	}
	string l,r;
	int lh=LengthMax(T->lchild,l);
	int rh=LengthMax(T->rchild,r);
	if(lh>=rh){
		s=T->data+l;
		return lh+1;
	}else{
		s=T->data+r;
		return rh+1;
	}
}
int main(){
	string s;
	BiTree T;
	CreateBiTree(T);
	cout<<LengthMax(T,s)<<endl;
	cout<<s<<endl; 
	return 0;
}
