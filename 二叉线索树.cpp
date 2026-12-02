#include <iostream>
#include "DrawATree.hh"
using namespace std;

typedef char TElemType;
typedef struct BiThrNode{
    TElemType data;
    struct BiThrNode *lchild,*rchild;
    int LTag,RTag;
}BiThrNode,*BiThrTree;
BiThrTree pre;

void InThreading(BiThrTree p){
    if(p){
        InThreading(p->lchild);
        if(!p->lchild){
            p->LTag=1;
            p->lchild=pre;
        }else p->LTag=0;
        if(!pre->rchild){
            pre->RTag = 1;
            pre->rchild = p;
        }else{
            pre->RTag = 0;
        }
        pre=p;
        InThreading(p->rchild);
    }
}

void InOrderThreading(BiThrTree &Thrt,BiThrTree T){
    Thrt=new BiThrNode;
    Thrt->LTag=0;
    Thrt->RTag = 1;
    Thrt->rchild = Thrt;
    if(!T){
        Thrt->lchild = Thrt;
    }else{
        Thrt->lchild = T;
        pre = Thrt;
        InThreading(T);
        pre->RTag = 1;
        pre->rchild = Thrt;
        Thrt->rchild = pre;
    }
}

void InOrderTraverse_Thr(BiThrTree Thrt){
    BiThrTree p = Thrt->lchild;
    while(p != Thrt)
    {
        while(p->LTag == 0)
            p = p->lchild;
        cout << p->data << " ";
        while(p->RTag == 1 && p->rchild != Thrt)
        {
            p = p->rchild;
            cout << p->data << " ";
        }
        p = p->rchild;
    }
    cout << endl;
}

void CreateBiThrTree(BiThrTree &T){
    char ch;
    cin >> ch;
    if(ch == '#') T = NULL;
    else{
        T = new BiThrNode;
        T->data = ch;
        T->LTag = 0;
        T->RTag = 0;
        CreateBiThrTree(T->lchild);
        CreateBiThrTree(T->rchild);
    }
}

int main(){
    BiThrTree T,Thrt;
    cout << "先序创建二叉树，#代表空结点：" << endl;
    CreateBiThrTree(T);

    cout << "\n标准树形输出：" << endl;
    Draw(T);   // ? 画图！在线索化之前！

    cout << "\n\n";
    InOrderThreading(Thrt, T);
    cout << "中序遍历线索二叉树结果：";
    InOrderTraverse_Thr(Thrt);

    return 0;
}

