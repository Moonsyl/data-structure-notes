#include <iostream>
#include <string>
#include <stack>
using namespace std;

#define OK 1
#define ERROR 0
#define OVERFLOW -2
#define MAXSIZE 100

typedef int ElemType;
typedef int QElemType;
typedef char SElemType;
typedef int Status;

/* ===================== 顺序表 ===================== */
typedef struct {
    ElemType *elem;
    int length;
} SqList;

Status InitSqList(SqList &L) {
    L.elem = new ElemType[MAXSIZE];
    if (!L.elem) exit(OVERFLOW);
    L.length = 0;
    return OK;
}

/* ---------- 1. 有序顺序表插入元素，保持递增有序 ---------- */
Status SqListInsertOrder(SqList &L, ElemType e) {
    if (L.length == MAXSIZE) return ERROR;
    int i = 0;
    while (i < L.length && L.elem[i] < e) i++;  // 找到插入位置
    for (int j = L.length; j > i; j--) {
        L.elem[j] = L.elem[j - 1];             // 元素后移
    }
    L.elem[i] = e;
    L.length++;
    return OK;
}

/* ---------- 2. 有序顺序表去重 ---------- */
Status SqListUnique(SqList &L) {
    if (L.length == 0) return ERROR;
    int k = 0;  // 结果表写位置
    for (int i = 1; i < L.length; i++) {
        if (L.elem[i] != L.elem[k]) {
            L.elem[++k] = L.elem[i];
        }
    }
    L.length = k + 1;
    return OK;
}

/* ---------- 3. 两个有序顺序表合并为一个有序顺序表（新开数组） ---------- */
Status MergeSqList(SqList A, SqList B, SqList &C) {
    InitSqList(C);
    int i = 0, j = 0, k = 0;
    while (i < A.length && j < B.length) {
        if (A.elem[i] <= B.elem[j]) C.elem[k++] = A.elem[i++];
        else                        C.elem[k++] = B.elem[j++];
    }
    while (i < A.length) C.elem[k++] = A.elem[i++];
    while (j < B.length) C.elem[k++] = B.elem[j++];
    C.length = k;
    return OK;
}

/* ---------- 4. 交集（两个有序表共同拥有的元素） ---------- */
Status Intersection(SqList A, SqList B, SqList &C) {
    InitSqList(C);
    int i = 0, j = 0, k = 0;
    while (i < A.length && j < B.length) {
        if (A.elem[i] == B.elem[j]) {
            C.elem[k++] = A.elem[i];
            i++; j++;
        } else if (A.elem[i] < B.elem[j]) i++;
        else                              j++;
    }
    C.length = k;
    return OK;
}

/* ---------- 5. 并集（两个表所有元素，有序表结果保持有序，自动去重） ---------- */
Status UnionSet(SqList A, SqList B, SqList &C) {
    InitSqList(C);
    int i = 0, j = 0, k = 0;
    while (i < A.length && j < B.length) {
        if (A.elem[i] < B.elem[j])      C.elem[k++] = A.elem[i++];
        else if (A.elem[i] > B.elem[j]) C.elem[k++] = B.elem[j++];
        else { C.elem[k++] = A.elem[i]; i++; j++; }  // 相等只取一个
    }
    while (i < A.length) C.elem[k++] = A.elem[i++];
    while (j < B.length) C.elem[k++] = B.elem[j++];
    C.length = k;
    return OK;
}

/* ---------- 6. 差集 A - B（在 A 中但不在 B 中的元素） ---------- */
Status Difference(SqList A, SqList B, SqList &C) {
    InitSqList(C);
    int i = 0, j = 0, k = 0;
    while (i < A.length && j < B.length) {
        if (A.elem[i] < B.elem[j])      C.elem[k++] = A.elem[i++];
        else if (A.elem[i] > B.elem[j]) j++;
        else { i++; j++; }              // 相等，都跳过
    }
    while (i < A.length) C.elem[k++] = A.elem[i++];
    C.length = k;
    return OK;
}

/* ---------- 7. 求最小值 ---------- */
Status MinElem(SqList L, ElemType &min) {
    if (L.length == 0) return ERROR;
    min = L.elem[0];
    for (int i = 1; i < L.length; i++)
        if (L.elem[i] < min) min = L.elem[i];
    return OK;
}

/* ---------- 8. 求最大值 ---------- */
Status MaxElem(SqList L, ElemType &max) {
    if (L.length == 0) return ERROR;
    max = L.elem[0];
    for (int i = 1; i < L.length; i++)
        if (L.elem[i] > max) max = L.elem[i];
    return OK;
}

/* ---------- 9. 求平均值（double 返回） ---------- */
double Average(SqList L) {
    if (L.length == 0) return 0.0;
    int sum = 0;
    for (int i = 0; i < L.length; i++) sum += L.elem[i];
    return (double)sum / L.length;
}

/* ---------- 10. 统计元素 e 出现次数 ---------- */
int CountElem(SqList L, ElemType e) {
    int cnt = 0;
    for (int i = 0; i < L.length; i++)
        if (L.elem[i] == e) cnt++;
    return cnt;
}

/* ===================== 单链表 ===================== */
typedef struct LNode {
    ElemType data;
    struct LNode *next;
} LNode, *LinkList;

Status InitLinkList(LinkList &L) {
    L = new LNode;
    if (!L) exit(OVERFLOW);
    L->next = NULL;
    return OK;
}

/* 尾插法建表：读入 n 个元素 */
Status ListTailInsert(LinkList &L, int n) {
    InitLinkList(L);
    LNode *s = L, *r;
    ElemType e;
    for (int i = 0; i < n; i++) {
        cin >> e;
        r = new LNode;
        r->data = e;
        r->next = s->next;
        s->next = r;
        s = r;
    }
    s->next = NULL;
    return OK;
}

/* 用数组建表（不读 cin，供自测使用） */
void BuildList(LinkList &L, int arr[], int n) {
    InitLinkList(L);
    LNode *tail = L;
    for (int i = 0; i < n; i++) {
        LNode *r = new LNode;
        r->data = arr[i];
        r->next = NULL;
        tail->next = r;
        tail = r;
    }
}

void PrintList(LinkList L) {
    for (LNode *p = L->next; p; p = p->next)
        cout << p->data << " ";
    cout << endl;
}

/* ---------- 11. 有序链表插入元素，保持递增 ---------- */
Status ListInsertOrder(LinkList L, ElemType e) {
    LNode *p = L, *q = new LNode;
    q->data = e;
    while (p->next && p->next->data < e) p = p->next;
    q->next = p->next;       // 先连后继，再改前驱
    p->next = q;
    return OK;
}

/* ---------- 12. 删除链表中值为 e 的所有结点（无序，一遍扫描） ---------- */
Status ListDeleteAllValue(LinkList L, ElemType e) {
    LNode *p = L, *q;
    while (p->next) {
        if (p->next->data == e) {
            q = p->next;
            p->next = q->next;
            delete q;
        } else {
            p = p->next;
        }
    }
    return OK;
}

/* ---------- 13. 判断链表是否带环（快慢指针） ---------- */
bool HasCycle(LinkList L) {
    LNode *fast = L->next, *slow = L->next;
    while (fast && fast->next) {
        fast = fast->next->next;
        slow = slow->next;
        if (fast == slow) return true;
    }
    return false;
}

/* ---------- 14. 找环入口结点（快慢指针 + 数学推导） ---------- */
LNode *CycleEntry(LinkList L) {
    LNode *fast = L->next, *slow = L->next;
    while (fast && fast->next) {
        fast = fast->next->next;
        slow = slow->next;
        if (fast == slow) break;
    }
    if (!fast || !fast->next) return NULL;  // 无环
    slow = L->next;
    while (slow != fast) {
        slow = slow->next;
        fast = fast->next;
    }
    return slow;
}

/* ---------- 15. 找链表中间结点（快慢指针，返回中间结点） ---------- */
LNode *MiddleNode(LinkList L) {
    LNode *fast = L->next, *slow = L->next;
    while (fast && fast->next) {
        fast = fast->next->next;
        slow = slow->next;
    }
    return slow;
}

/* ---------- 16. 逆序输出链表（递归，从尾到头） ---------- */
void PrintReverseR(LNode *p) {
    if (!p) return;
    PrintReverseR(p->next);
    cout << p->data << " ";
}
void PrintReverse(LinkList L) {
    PrintReverseR(L->next);
    cout << endl;
}

/* ---------- 17. 逆序输出链表（辅助栈，非递归） ---------- */
void PrintReverseStack(LinkList L) {
    stack<ElemType> st;
    for (LNode *p = L->next; p; p = p->next) st.push(p->data);
    while (!st.empty()) {
        cout << st.top() << " ";
        st.pop();
    }
    cout << endl;
}

/* ---------- 18. 判断两个链表是否相交（地址相同即相交） ---------- */
bool IsIntersect(LinkList A, LinkList B) {
    LNode *p = A->next;
    while (p) {
        for (LNode *q = B->next; q; q = q->next)
            if (p == q) return true;
        p = p->next;
    }
    return false;
}

/* ---------- 19. 删除无序链表中所有重复结点（O(n2) 双重循环） ---------- */
Status DeleteDuplicateUnorder(LinkList L) {
    LNode *p = L->next, *q, *pre, *nxt;
    while (p) {
        nxt = p->next;          // 先保存 p 的后继，避免 p 被误删
        pre = p;
        q = p->next;
        while (q) {
            if (q->data == p->data) {
                pre->next = q->next;
                delete q;
                q = pre->next;
            } else {
                pre = q;
                q = q->next;
            }
        }
        p = nxt;
    }
    return OK;
}

/* ===================== 栈：顺序栈（字符型） ===================== */
typedef struct {
    SElemType *top;
    SElemType *base;
    int stacksize;
} SqStack;

Status InitStack(SqStack &S) {
    S.base = new SElemType[MAXSIZE];
    if (!S.base) exit(OVERFLOW);
    S.top = S.base;
    S.stacksize = MAXSIZE;
    return OK;
}
Status Push(SqStack &S, SElemType e) {
    if (S.top - S.base == S.stacksize) return ERROR;
    *S.top++ = e;
    return OK;
}
Status Pop(SqStack &S, SElemType &e) {
    if (S.top == S.base) return ERROR;
    e = *--S.top;
    return OK;
}
Status StackEmpty(SqStack S) {
    if (S.top == S.base) return OK;
    return ERROR;
}

/* ---------- 20. 两个队列模拟一个栈 ---------- */
typedef struct { QElemType base[MAXSIZE]; int front, rear; } Q2;
void Q2Init(Q2 &q) { q.front = q.rear = 0; }
bool Q2Empty(Q2 q) { return q.front == q.rear; }
int Q2Size(Q2 q) { return (q.rear - q.front + MAXSIZE) % MAXSIZE; }
Status Q2In(Q2 &q, QElemType e) {
    if ((q.rear + 1) % MAXSIZE == q.front) return ERROR;
    q.base[q.rear] = e;
    q.rear = (q.rear + 1) % MAXSIZE;
    return OK;
}
Status Q2Out(Q2 &q, QElemType &e) {
    if (Q2Empty(q)) return ERROR;
    e = q.base[q.front];
    q.front = (q.front + 1) % MAXSIZE;
    return OK;
}
/* 栈：push 进非空队列；pop 把前面 n-1 个挪到另一个队列，最后一个出队 */
Q2 q1, q2;
void StackInit() { Q2Init(q1); Q2Init(q2); }
Status MyPushStack(QElemType e) {
    if (!Q2Empty(q1)) return Q2In(q1, e);
    if (!Q2Empty(q2)) return Q2In(q2, e);
    return Q2In(q1, e);  // 都空，默认进 q1
}
Status MyPopStack(QElemType &e) {
    if (Q2Empty(q1) && Q2Empty(q2)) return ERROR;
    QElemType x;
    if (!Q2Empty(q1)) {
        while (Q2Size(q1) > 1) { Q2Out(q1, x); Q2In(q2, x); }
        Q2Out(q1, e);
    } else {
        while (Q2Size(q2) > 1) { Q2Out(q2, x); Q2In(q1, x); }
        Q2Out(q2, e);
    }
    return OK;
}

/* ---------- 21. 中缀表达式转后缀表达式 ---------- */
int Priority(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;  // '(' 在栈内优先级最低
}
string InfixToPostfix(string infix) {
    SqStack S;
    InitStack(S);
    string post;
    for (int i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];
        if (c >= '0' && c <= '9') {
            post += c;  // 操作数直接输出
        } else if (c == '(') {
            Push(S, c);
        } else if (c == ')') {
            SElemType op;
            while (Pop(S, op) && op != '(') post += op;
        } else {  // 运算符
            SElemType op;
            while (!StackEmpty(S) && S.top[-1] != '(' &&
                   Priority(S.top[-1]) >= Priority(c)) {
                Pop(S, op);
                post += op;
            }
            Push(S, c);
        }
    }
    SElemType op;
    while (Pop(S, op)) post += op;
    delete[] S.base;
    return post;
}

/* ---------- 22. 十进制整数转二进制（栈：除基取余，倒序输出） ---------- */
string DecimalToBinary(int n) {
    SqStack S;
    InitStack(S);
    if (n == 0) { delete[] S.base; return "0"; }
    while (n > 0) {
        Push(S, '0' + n % 2);
        n /= 2;
    }
    string s;
    SElemType c;
    while (Pop(S, c)) s += c;
    delete[] S.base;
    return s;
}

/* ---------- 23. 十进制整数转八进制 ---------- */
string DecimalToOctal(int n) {
    SqStack S;
    InitStack(S);
    if (n == 0) { delete[] S.base; return "0"; }
    while (n > 0) {
        Push(S, '0' + n % 8);
        n /= 8;
    }
    string s;
    SElemType c;
    while (Pop(S, c)) s += c;
    delete[] S.base;
    return s;
}

/* ---------- 24. 括号嵌套深度（最大深度，只含圆括号） ---------- */
int BracketDepth(string s) {
    SqStack S;
    InitStack(S);
    int depth = 0, maxDepth = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == '(') {
            Push(S, '(');
            depth++;
            if (depth > maxDepth) maxDepth = depth;
        } else if (s[i] == ')') {
            SElemType dummy;
            Pop(S, dummy);
            depth--;
        }
    }
    delete[] S.base;
    return maxDepth;
}

/* ===================== 自测 main ===================== */
int main() {
    /* ---- 顺序表 ---- */
    SqList A, B, C;
    InitSqList(A); InitSqList(B);
    int a[] = {1, 3, 5, 7, 9};
    int b[] = {2, 3, 5, 8};
    for (int i = 0; i < 5; i++) A.elem[i] = a[i]; A.length = 5;
    for (int i = 0; i < 4; i++) B.elem[i] = b[i]; B.length = 4;

    SqListInsertOrder(A, 6);
    cout << "1. 有序插入6: ";
    for (int i = 0; i < A.length; i++) cout << A.elem[i] << " "; cout << endl;

    SqList D; InitSqList(D);
    int d[] = {1, 1, 2, 3, 3, 3, 5};
    for (int i = 0; i < 7; i++) D.elem[i] = d[i]; D.length = 7;
    SqListUnique(D);
    cout << "2. 有序去重: ";
    for (int i = 0; i < D.length; i++) cout << D.elem[i] << " "; cout << endl;

    MergeSqList(A, B, C);
    cout << "3. 合并 A+B: ";
    for (int i = 0; i < C.length; i++) cout << C.elem[i] << " "; cout << endl;

    SqList R;
    Intersection(A, B, R);
    cout << "4. 交集: ";
    for (int i = 0; i < R.length; i++) cout << R.elem[i] << " "; cout << endl;

    UnionSet(A, B, R);
    cout << "5. 并集: ";
    for (int i = 0; i < R.length; i++) cout << R.elem[i] << " "; cout << endl;

    Difference(A, B, R);
    cout << "6. 差集 A-B: ";
    for (int i = 0; i < R.length; i++) cout << R.elem[i] << " "; cout << endl;

    ElemType mn, mx;
    MinElem(A, mn); MaxElem(A, mx);
    cout << "7. 最小值=" << mn << " 最大值=" << mx << " 平均=" << Average(A)
         << " 元素3出现次数=" << CountElem(A, 3) << endl;

    /* ---- 链表 ---- */
    int la[] = {1, 2, 4, 6, 7, 8};
    LinkList L;
    BuildList(L, la, 6);
    ListInsertOrder(L, 4);
    cout << "11. 有序插入4: "; PrintList(L);

    ListDeleteAllValue(L, 3);
    cout << "12. 删除所有3: "; PrintList(L);

    LNode *mid = MiddleNode(L);
    cout << "15. 中间结点=" << (mid ? mid->data : -1) << endl;

    cout << "16. 递归逆序输出: "; PrintReverse(L);
    cout << "17. 栈逆序输出: "; PrintReverseStack(L);

    int lu[] = {1, 2, 1, 3, 2};
    LinkList U;
    BuildList(U, lu, 5);
    DeleteDuplicateUnorder(U);
    cout << "19. 无序去重: "; PrintList(U);

    cout << "13. 是否带环(无环)=" << (HasCycle(L) ? "是" : "否") << endl;

    /* ---- 栈/队列 ---- */
    cout << "\n20. 两队列模拟栈: push 10 20 30, 弹出两次" << endl;
    StackInit();
    MyPushStack(10); MyPushStack(20); MyPushStack(30);
    QElemType x;
    MyPopStack(x); cout << "  pop=" << x << "  ";
    MyPopStack(x); cout << "pop=" << x << endl;

    cout << "21. 中缀 A*B+C/D 转后缀: "
         << InfixToPostfix("2*3+4/2") << endl;

    cout << "22. 十进制13转二进制: " << DecimalToBinary(13) << endl;
    cout << "23. 十进制13转八进制: " << DecimalToOctal(13) << endl;
    cout << "24. ((a+b)*(c+d)) 嵌套深度: "
         << BracketDepth("((a+b)*(c+d))") << endl;

    return 0;
}

