#include <iostream>
#include <string>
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
void Leafcount(BiTree T,int &count0){
	if(T==NULL) return;
	else if(!T->lchild&&!T->rchild) count0++;
	Leafcount(T->lchild,count0);
	Leafcount(T->rchild,count0);
}
void reverseStr(char s[], int n)
{
	int i=0,j=n-1;
	while(i<j)
	{
		char t=s[i];
		s[i]=s[j];
		s[j]=t;
		i++;j--;
	}
}
void PrintL(BiTree T, char path[], int &len)
{
	if(!T) return;
	path[len] = T->data;
	len++;  
	if(!T->lchild && !T->rchild)
	{
		path[len] = '\0'; 
		reverseStr(path, len);
		cout << path << endl;
		reverseStr(path, len); 
	}
	PrintL(T->lchild, path, len);
	PrintL(T->rchild, path, len);
	len--;  
}
int main(){
	char path[100];
	int len = 0;
	BiTree T;
	CreateBiTree(T);
	int count0=0;
	Leafcount(T,count0);
	cout<<count0<<endl;
	PrintL(T, path, len);
	return 0;
}
