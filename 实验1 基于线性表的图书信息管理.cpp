#include <iostream>
#include <cstring>
#include <iomanip>
#include <cmath>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -1
#define MAXSIZE 10000
typedef struct{
	char no[20];
	char name[50];
	float price;
}Book;
typedef struct{
	Book *elem;
	int length;
}SqList;
typedef struct LNode{
	Book data;
	struct LNode *next;
}LNode,*LinkList;
bool InitSqList(SqList &L) {
    L.elem = new Book[MAXSIZE];
    if (!L.elem) return false;
    L.length = 0;
    return true;
}
void DestroySqList(SqList &L) {
    if(L.elem != NULL)
    {
        delete[] L.elem;
        L.elem = NULL;
    }
    L.length = 0;
}
bool SqListAppend(SqList &L, Book e)
{
    if(L.length >= MAXSIZE) return false;
    L.elem[L.length++] = e;
    return true;
}
void ReadByZero(SqList &L)
{
    DestroySqList(L);
    InitSqList(L);
    Book b;
    while(cin >> b.no >> b.name >> b.price)
    {
        if(strcmp(b.no,"0")==0 && strcmp(b.name,"0")==0 && b.price==0)
            break;
        SqListAppend(L,b);
    }
}
void ReadByN(SqList &L)
{
    DestroySqList(L);
    InitSqList(L);
    int n;
    cin >> n;
    Book b;
    for(int i=0;i<n;i++)
    {
        cin >> b.no >> b.name >> b.price;
        SqListAppend(L,b);
    }
}

//1
void Sq_CreatePrint(SqList &L)
{
    cout << L.length << endl;
    cout << fixed << setprecision(2);
    for(int i=0;i<L.length;i++)
    {
        cout << L.elem[i].no << " " << L.elem[i].name << " " << L.elem[i].price << endl;
    }
}
//2
void Sq_SortByPrice(SqList &L)
{
    Book t;
    for(int i=0;i<L.length-1;i++)
    {
        for(int j=0;j<L.length-1-i;j++)
        {
            if(L.elem[j].price < L.elem[j+1].price)
            {
                t = L.elem[j];
                L.elem[j] = L.elem[j+1];
                L.elem[j+1] = t;
            }
        }
    }
    cout << L.length << endl;
    cout << fixed << setprecision(2);
    for(int i=0;i<L.length;i++)
        cout << L.elem[i].no << " " << L.elem[i].name << " " << L.elem[i].price << endl;
}
//3.
void BookModify(SqList &L)
{
    if(L.length == 0) return;
    float sum = 0.0;
    for(int i = 0; i < L.length; i++)
    {
        sum += L.elem[i].price;
    }
    float avg = sum / L.length;
    cout << fixed << setprecision(2) << avg << endl;

    for(int i = 0; i < L.length; i++)
    {
        if(L.elem[i].price < avg)
        {
            L.elem[i].price *= 1.2;
        }
        else
        {
            L.elem[i].price *= 1.1;
        }
        cout << L.elem[i].no << " " << L.elem[i].name << " " << fixed << setprecision(2) << L.elem[i].price << endl;
    }
}
//4
void Sq_Reverse(SqList &L)
{
    int l=0, r=L.length-1;
    Book t;
    while(l<r)
    {
        t = L.elem[l];
        L.elem[l] = L.elem[r];
        L.elem[r] = t;
        l++; r--;
    }
    cout << L.length << endl;
    cout << fixed << setprecision(2);
    for(int i=0;i<L.length;i++)
        cout << L.elem[i].no << " " << L.elem[i].name << " " << L.elem[i].price << endl;
}
//5
void Sq_FindMax(SqList &L)
{
    if(L.length == 0) return;
    float maxp = L.elem[0].price;
    for(int i=1;i<L.length;i++)
        if(L.elem[i].price > maxp) maxp = L.elem[i].price;

    int cnt = 0;
    for(int i=0;i<L.length;i++)
    {
        if(fabs(L.elem[i].price - maxp) < 1e-6)
            cnt++;
    }
    cout << cnt << endl;

    cout << fixed << setprecision(2);
    for(int i=0;i<L.length;i++)
    {
        if(fabs(L.elem[i].price - maxp) < 1e-6)
            cout << L.elem[i].no << " " << L.elem[i].name << " " << L.elem[i].price << endl;
    }
}
//6
void Sq_FindByName(SqList &L)
{
    int m;
    cin >> m;
    char tarName[50];
    for(int t = 0; t < m; t++)
    {
        cin >> tarName;
        int k = 0;
        for(int i = 0; i < L.length; i++)
        {
            if(strcmp(L.elem[i].name, tarName) == 0)
                k++;
        }
        if(k == 0)
        {
            cout << "抱歉，没有你的最爱！" << endl;
        }
        else
        {
            cout << k << endl;
            cout << fixed << setprecision(2);
            for(int i = 0; i < L.length; i++)
            {
                if(strcmp(L.elem[i].name, tarName) == 0)
                {
                    cout << L.elem[i].no << " " << L.elem[i].name << " " << L.elem[i].price << endl;
                }
            }
        }
    }
}
//7
void Sq_FindBest(SqList &L)
{
    int m;
    cin >> m;
    int idx;
    for(int t = 0; t < m; t++)
    {
        cin >> idx;
        if(idx < 1 || idx > L.length)
        {
            cout << "抱歉，最佳位置上的图书不存在！" << endl;
        }
        else
        {
            cout << fixed << setprecision(2);
            Book b = L.elem[idx - 1];
            cout << b.no << " " << b.name << " " << b.price << endl;
        }
    }
}
//8
bool SqListInsert(SqList &L, int pos, Book e)
{
    if(pos <1 || pos > L.length+1 || L.length >= MAXSIZE) return false;
    for(int i=L.length; i>=pos; i--)
        L.elem[i] = L.elem[i-1];
    L.elem[pos-1] = e;
    L.length++;
    return true;
}
void Sq_InsertBook(SqList &L)
{
    int pos; Book b;
    cin >> pos;
    cin >> b.no >> b.name >> b.price;
    bool ok = SqListInsert(L,pos,b);
    if(!ok){
    	cout<<"抱歉，入库位置非法！"<<endl;
    	return;
	}
    cout << L.length << endl;
    cout << fixed << setprecision(2);
    for(int i=0;i<L.length;i++)
        cout << L.elem[i].no << " " << L.elem[i].name << " " << L.elem[i].price << endl;
}
//9
bool SqListDelByPos(SqList &L, int pos)
{
    if(pos < 1 || pos > L.length)
        return false;
    int i = pos - 1;
    for(int j = i; j < L.length - 1; j++)
    {
        L.elem[j] = L.elem[j+1];
    }
    L.length--;
    return true;
}
void Sq_DeleteByPos(SqList &L)
{
    int pos;
    cin >> pos;
    bool ok = SqListDelByPos(L, pos);
    if(!ok)
    {
        cout << "抱歉，出库位置非法！" << endl;
        return;
    }
    cout << fixed << setprecision(2);
    for(int i=0;i<L.length;i++)
    {
        cout << L.elem[i].no << " " << L.elem[i].name << " " << L.elem[i].price << endl;
    }
}
//10
void Sq_Distinct(SqList &L)
{
    int k=0;
    for(int i=0;i<L.length;i++)
    {
        bool repeat = false;
        for(int j=0;j<k;j++)
        {
            if(strcmp(L.elem[j].no, L.elem[i].no)==0)
            { repeat=true; break; }
        }
        if(!repeat)
        {
            L.elem[k] = L.elem[i];
            k++;
        }
    }
    L.length = k;
    cout << L.length << endl;
    cout << fixed << setprecision(2);
    for(int i=0;i<L.length;i++)
        cout << L.elem[i].no << " " << L.elem[i].name << " " << L.elem[i].price << endl;
}
bool InitLinkList(LinkList &L) {
    L = new LNode;
    L->next = NULL;
    return true;
}
void DestroyLinkList(LinkList &L) {
    LNode *p = L, *q;
    while(p) { q=p; p=p->next; delete q; }
    L = NULL;
}
void Link_Append(LinkList &L, Book b)
{
    LNode *p = L;
    while(p->next) p = p->next;
    LNode *s = new LNode;
    s->data = b; s->next = NULL;
    p->next = s;
}
void LinkReadByZero(LinkList &L)
{
    DestroyLinkList(L);
    InitLinkList(L);
    Book b;
    while(cin >> b.no >> b.name >> b.price)
    {
        if(strcmp(b.no,"0")==0 && strcmp(b.name,"0")==0 && b.price==0) break;
        Link_Append(L,b);
    }
}
void LinkReadByN(LinkList &L)
{
    DestroyLinkList(L);
    InitLinkList(L);
    int n;
    cin >> n;
    Book b;
    for(int i=0;i<n;i++)
    {
        cin >> b.no >> b.name >> b.price;
        Link_Append(L,b);
    }
}
//11
void Link_CreatePrint(LinkList &L)
{
    int cnt=0; LNode *p=L->next;
    while(p) { cnt++; p=p->next; }
    cout << cnt << endl;
    cout << fixed << setprecision(2);
    p = L->next;
    while(p)
    {
        cout << p->data.no << " " << p->data.name << " " << p->data.price << endl;
        p = p->next;
    }
}
//12
void Link_SortByPrice(LinkList &L)
{
    if(L->next == NULL) return;
    LNode *p = L->next;
    int n=0;
    while(p){n++; p=p->next;}
    for(int i=0;i<n-1;i++)
    {
        LNode *q = L->next;
        for(int j=0;j<n-1-i;j++)
        {
            if(q->data.price < q->next->data.price)
            {
                Book t = q->data;
                q->data = q->next->data;
                q->next->data = t;
            }
            q = q->next;
        }
    }
    cout << n << endl;
    cout << fixed << setprecision(2);
    p = L->next;
    while(p)
    {
        cout << p->data.no << " " << p->data.name << " " << p->data.price << endl;
        p = p->next;
    }
}
//13
void Link_Modify(LinkList &L)
{
    if(L->next == NULL) return;
    float sum = 0.0;
    LNode *p = L->next;
    while(p != NULL)
    {
        sum += p->data.price;
        p = p->next;
    }
    int n = 0;
    p = L->next;
    while(p != NULL)
    {
        n++;
        p = p->next;
    }
    float avg = sum / n;
    cout << fixed << setprecision(2) << avg << endl;

    p = L->next;
    while(p != NULL)
    {
        if(p->data.price < avg)
        {
            p->data.price *= 1.2;
        }
        else
        {
            p->data.price *= 1.1;
        }
        cout << p->data.no << " " << p->data.name << " " << fixed << setprecision(2) << p->data.price << endl;
        p = p->next;
    }
}
//14
void Link_Reverse(LinkList &L)
{
    LNode *pre=NULL, *cur=L->next, *nex;
    while(cur)
    {
        nex = cur->next;
        cur->next = pre;
        pre = cur;
        cur = nex;
    }
    L->next = pre;
    int cnt=0; LNode *p=L->next; while(p){cnt++; p=p->next;}
    cout << cnt << endl;
    cout << fixed << setprecision(2);
    p = L->next;
    while(p)
    { cout << p->data.no << " " << p->data.name << " " << p->data.price << endl; p=p->next; }
}
//15
void Link_FindMax(LinkList &L)
{
    LNode *p=L->next;
    if(!p) return;
    float maxp = p->data.price;
    while(p)
    {
        if(p->data.price>maxp) maxp = p->data.price;
        p=p->next;
    }
    int cnt=0;
    p = L->next;
    while(p)
    {
        if(fabs(p->data.price - maxp) < 1e-6)
            cnt++;
        p = p->next;
    }
    cout << cnt << endl;
    cout << fixed << setprecision(2);
    p = L->next;
    while(p)
    {
        if(fabs(p->data.price - maxp) < 1e-6)
            cout << p->data.no << " " << p->data.name << " " << p->data.price << endl;
        p = p->next;
    }
}
//16
void Link_FindByName(LinkList &L)
{
    int m;
    cin >> m;
    char tarName[50];
    for(int t=0;t<m;t++)
    {
        cin >> tarName;
        LNode *p = L->next;
        int k = 0;
        while(p)
        {
            if(strcmp(p->data.name, tarName) == 0)
                k++;
            p = p->next;
        }
        if(k == 0)
        {
            cout << "抱歉，没有你的最爱！" << endl;
        }
        else
        {
            cout << k << endl;
            cout << fixed << setprecision(2);
            p = L->next;
            while(p)
            {
                if(strcmp(p->data.name, tarName) == 0)
                {
                    cout << p->data.no << " " << p->data.name << " " << p->data.price << endl;
                }
                p = p->next;
            }
        }
    }
}
//17
void Link_FindBest(LinkList &L)
{
    int m;
    cin >> m;
    int idx;
    for(int t=0;t<m;t++)
    {
        cin >> idx;
        if(idx < 1)
        {
            cout << "抱歉，最佳位置上的图书不存在！" << endl;
            continue;
        }
        LNode *p = L->next;
        int cur = 1;
        while(p != NULL && cur < idx)
        {
            p = p->next;
            cur++;
        }
        if(p == NULL)
        {
            cout << "抱歉，最佳位置上的图书不存在！" << endl;
        }
        else
        {
            cout << fixed << setprecision(2);
            cout << p->data.no << " " << p->data.name << " " << p->data.price << endl;
        }
    }
}
//18
bool LinkInsert(LinkList &L, int pos, Book e)
{
    if(pos<1) return false;
    LNode *p=L; int j=0;
    while(p && j<pos-1) { p=p->next; j++; }
    if(!p) return false;
    LNode *s = new LNode;
    s->data = e; s->next = p->next; p->next = s;
    return true;
}
void Link_InsertBook(LinkList &L)
{
    int pos; Book b; cin >> pos >> b.no >> b.name >> b.price;
    bool ok = LinkInsert(L,pos,b);
    if(!ok)
    {
        cout<<"抱歉，入库位置非法！"<<endl;
        return;
    }
    int cnt=0; LNode *p=L->next; while(p){cnt++; p=p->next;}
    cout << cnt << endl;
    cout << fixed << setprecision(2);
    p = L->next;
    while(p)
    { cout << p->data.no << " " << p->data.name << " " << p->data.price << endl; p=p->next; }
}
//19
bool LinkListDelByPos(LinkList &L, int pos)
{
    if(pos < 1) return false;
    LNode *p = L;
    int i = 0;
    while(p->next != NULL && i < pos - 1)
    {
        p = p->next;
        i++;
    }
    if(p->next == NULL) return false;
    LNode *q = p->next;
    p->next = q->next;
    delete q;
    return true;
}
void Link_DeleteByPos(LinkList &L)
{
    int pos;
    cin >> pos;
    bool ok = LinkListDelByPos(L, pos);
    if(!ok)
    {
        cout << "抱歉，出库位置非法！" << endl;
        return;
    }
    cout << fixed << setprecision(2);
    LNode *p = L->next;
    while(p != NULL)
    {
        cout << p->data.no << " " << p->data.name << " " << p->data.price << endl;
        p = p->next;
    }
}
//20
void Link_Distinct(LinkList &L)
{
    LNode *p=L->next, *pre=L;
    while(p)
    {
        LNode *q = L->next;
        bool repeat = false;
        while(q != p)
        {
            if(strcmp(q->data.no, p->data.no)==0)
            { repeat=true; break; }
            q = q->next;
        }
        if(repeat)
        {
            pre->next = p->next;
            delete p;
            p = pre->next;
        }
        else
        {
            pre = p;
            p = p->next;
        }
    }
    int cnt=0; p=L->next; while(p){cnt++; p=p->next;}
    cout << cnt << endl;
    cout << fixed << setprecision(2);
    p = L->next;
    while(p)
    { cout << p->data.no << " " << p->data.name << " " << p->data.price << endl; p=p->next; }
}
int main()
{
    SqList sq;
    LinkList li;
    InitSqList(sq);
    InitLinkList(li);
    int op;
    cin >> op;
    switch(op)
    {
        case 1: ReadByZero(sq); Sq_CreatePrint(sq); break;
        case 2: ReadByZero(sq); Sq_SortByPrice(sq); break;
        case 3: ReadByZero(sq); BookModify(sq); break;

        case 4: ReadByN(sq); Sq_Reverse(sq); break;
        case 5: ReadByN(sq); Sq_FindMax(sq); break;
        case 6: ReadByN(sq); Sq_FindByName(sq); break;
        case 7: ReadByN(sq); Sq_FindBest(sq); break;
        case 8: ReadByN(sq); Sq_InsertBook(sq); break;
        case 9: ReadByN(sq); Sq_DeleteByPos(sq); break;
        case 10: ReadByN(sq); Sq_Distinct(sq); break;

        case 11: LinkReadByZero(li); Link_CreatePrint(li); break;
        case 12: LinkReadByZero(li); Link_SortByPrice(li); break;
        case 13: LinkReadByZero(li); Link_Modify(li); break;

        case 14: LinkReadByN(li); Link_Reverse(li); break;
        case 15: LinkReadByN(li); Link_FindMax(li); break;
        case 16: LinkReadByN(li); Link_FindByName(li); break;
        case 17: LinkReadByN(li); Link_FindBest(li); break;
        case 18: LinkReadByN(li); Link_InsertBook(li); break;
        case 19: LinkReadByN(li); Link_DeleteByPos(li); break;
        case 20: LinkReadByN(li); Link_Distinct(li); break;
    }
    DestroySqList(sq);
    DestroyLinkList(li);
    return 0;
}

