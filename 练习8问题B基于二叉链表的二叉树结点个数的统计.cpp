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
void Count(BiTree T,int &count0,int &count1,int &count2){
	if(T==NULL) return;
    if(T->lchild&&T->rchild){
    	count2++;
	}
	else if(!T->lchild&&!T->rchild){
		count0++;
	}
	else{
		count1++;
	}
	Count(T->lchild,count0,count1,count2);
	Count(T->rchild,count0,count1,count2);
}
int main() {
    BiTree T;
    CreateBiTree(T);
    int count0=0,count1=0,count2=0;
    Count(T,count0,count1,count2);
	cout<<count0<<" "<<count1<<" "<<count2<<endl;
    return 0;
}
