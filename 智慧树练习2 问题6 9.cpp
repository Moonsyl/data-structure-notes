#include <iostream>
using namespace std;
typedef int ElemType;
typedef struct DNode{
    ElemType data;
    struct DNode *prior;
    struct DNode *next;
}DNode,*DLinkList;

//初始化双向循环链表（带头结点）
DLinkList InitDList(){
    DLinkList L = new DNode;
    L->next = L;
    L->prior = L;
    return L;
}

//尾插创建双向循环链表
void DListTailInsert(DLinkList &L,ElemType x){
    DNode *s = new DNode;
    s->data = x;
    DNode *tail = L->prior;
    s->next = L;
    L->prior = s;
    tail->next = s;
    s->prior = tail;
}

//打印双向循环链表
void PrintDList(DLinkList L){
    DNode *p = L->next;
    while(p != L){
        cout<<p->data<<" ";
        p = p->next;
    }
    cout<<endl;
}

//第9题核心函数，交换p和它的前驱结点
void Exchange(DNode *p){
    DNode *pre = p->prior;
    DNode *pre_pre = pre->prior;
    DNode *nex = p->next;

    pre_pre->next = p;
    p->prior = pre_pre;

    pre->next = nex;
    nex->prior = pre;

    p->next = pre;
    pre->prior = p;
}

int main(){
    DLinkList L = InitDList();
    DListTailInsert(L,1);
    DListTailInsert(L,2);
    DListTailInsert(L,3);
    DListTailInsert(L,4);
    cout<<"交换前：";
    PrintDList(L);

    DNode *p = L->next->next->next; //p指向结点3，前驱是2
    Exchange(p);
    cout<<"交换后：";
    PrintDList(L);
    return 0;
}

