#include <iostream>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -1
#define MAXSIZE 100
typedef int Status;
typedef int ElemType;
typedef struct LNode{
	ElemType data;
	struct LNode *next;
}LNode,*LinkList;
Status InitList(LinkList &L){
	L=new LNode;
	if(!L) exit(OVERFLOW);
	L->next=NULL;
	return OK;
}
Status ListHeadInsert(LinkList &L){
	InitList(L);
	int n;
	ElemType e;
	cin>>n;
	LNode *s;
	for(int i=0;i<n;i++){
		cin>>e;
		s=new LNode;
	    s->data=e;
	    s->next=L->next;
	    L->next=s;
	}
	return OK;
}
Status ListTailInsert(LinkList &L){
	InitList(L);
	int n;
	ElemType e;
	cin>>n;
	LNode *r=L,*s;
	for(int i=0;i<n;i++){
		cin>>e;
		s=new LNode;
		s->data=e;
		s->next=r->next;
		r->next=s;
		r=s;
	}
	r->next=NULL;
	return OK;
}
Status ListInsert(LinkList &L,int i,ElemType e){
	if(i<1) return ERROR;
	int j=0;
	LNode *p=L,*q;
	q=new LNode;
	q->data=e;
	while(p&&j<i-1){
		p=p->next;
		j++;
	}
	q->next=p->next;
	p->next=q;
	return OK;
}
Status ListDelete(LinkList &L,int i,ElemType &e){
	int j=0;
	LNode *p=L;
	while(p->next&&j<i-1){
		p=p->next;
		j++;
	}
	LNode *q=p->next;
	e=q->data;
	p->next=q->next;
	return OK;
}
Status GetElem(LinkList L,int i,ElemType &e){
	if(i<1) return ERROR;
	LNode *p=L->next;
	int j=1;
	while(p&&j<i){
		p=p->next;
		j++;
	}
	if(!p) return ERROR;
	e=p->data;
	return OK;
}
int LocateElem(LinkList L,ElemType e){
	LNode *p=L->next;
	int j=1;
	while(p){
		if(p->data==e) return j;
		p=p->next;
		j++;
	}
	return 0;
}
int ListLength(LinkList L){
	LNode *p=L->next;
	int count=0;
	while(p){
		count++;
		p=p->next;
	}
	return count;
}
void ReverseList(LinkList &L){
	LNode *p=L->next,*q;
	L->next=NULL;
	while(p){
		q=p;
		p=p->next;
		q->next=L->next;
		L->next=q;
	}
}
void DelAllX(LinkList &L,ElemType x){
	LNode *p=L,*q;
	while(p->next){
		if(p->next->data==x){
			q=p->next;
			p->next=q->next;
			delete q;
		}else{
			p=p->next;
		}
	}
}
void MergeList(LinkList La,LinkList Lb,LinkList &Lc){
	LNode *pa=La->next,*pb=Lb->next,*pc;
	Lc=new LNode;
	Lc->next=NULL;
	pc=Lc;
	while(pa&&pb){
		if(pa->data<=pb->data){
			pc->next=pa;
			pc=pa;
			pa=pa->next;
		}else{
			pc->next=pb;
			pc=pb;
			pb=pb->next;
		}
	}
	pc->next=pa?pa:pb;
}
void PrintList(LinkList L){
	LNode *p=L->next;
	while(p){
		cout<<p->data<<" ";
		p=p->next;
	}
	cout<<endl;
}
int main() {
    LinkList L,La,Lb,Lc;
    ElemType e;
    Status st;
    int pos,len;
    cout << "=====头插建表=====\n";
    ListHeadInsert(L);
    cout << "头插结果：";
    PrintList(L);
    cout << "\n=====按位查找=====\n";
    st = GetElem(L,2,e);
    if(st == OK) cout << "第2个元素：" << e << endl;
    else cout << "位置非法\n";
    cout << "\n=====按值查找=====\n";
    pos = LocateElem(L,3);
    if(pos != 0) cout << "元素3在位置：" << pos << endl;
    else cout << "未找到\n";
    cout << "\n=====表长=====\n";
    len = ListLength(L);
    cout << "链表长度：" << len << endl;
    cout << "\n=====第3位插入 99=====\n";
    st = ListInsert(L,3,99);
    if(st == OK) PrintList(L);
    else cout << "插入失败\n";
    cout << "\n=====删除第2个元素=====\n";
    st = ListDelete(L,2,e);
    if(st == OK){
        cout << "被删元素：" << e << endl;
        PrintList(L);
    }else cout << "删除失败\n";
    cout << "\n=====逆置链表=====\n";
    ReverseList(L);
    cout << "逆置后：";
    PrintList(L);
    cout << "\n=====删除所有等于5的结点=====\n";
    DelAllX(L,5);
    cout << "删除后：";
    PrintList(L);
    cout << "\n=====尾插建立两个有序表La、Lb=====\n";
    ListTailInsert(La);
    ListTailInsert(Lb);
    cout << "La："; PrintList(La);
    cout << "Lb："; PrintList(Lb);
    MergeList(La,Lb,Lc);
    cout << "合并有序Lc："; PrintList(Lc);
    return 0;
}
