#include <iostream>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -1
typedef int Status;
typedef int QElemType;
// 链队结点
typedef struct QNode {
    QElemType data;
    struct QNode *next;
} QNode, *QueuePtr;
// 链队列结构：头指针、尾指针
typedef struct {
    QueuePtr front;  // 队头指针（指向头结点）
    QueuePtr rear;   // 队尾指针（指向最后一个元素结点）
} LinkQueue;

// 初始化链队列：创建头结点
Status InitQueue(LinkQueue &Q) {
    Q.front = Q.rear = new QNode;
    if (!Q.front) exit(OVERFLOW);
    Q.front->next = NULL;
    return OK;
}
// 判断队列是否为空
Status QueueEmpty(LinkQueue Q) {
    if (Q.front == Q.rear)
        return OK;
    else
        return ERROR;
}

// 入队：在队尾添加元素
Status EnQueue(LinkQueue &Q, QElemType e) {
    QNode *p = new QNode;
    if (!p) exit(OVERFLOW);
    p->data = e;
    p->next = NULL;
    Q.rear->next = p;
    Q.rear = p;
    return OK;
}

// 出队：删除队头元素（头结点后面第一个）
Status DeQueue(LinkQueue &Q, QElemType &e) {
    if (QueueEmpty(Q)) return ERROR;
    QNode *p = Q.front->next;
    e = p->data;
    Q.front->next = p->next;
    // 如果删掉的是最后一个元素，rear要回头指向头结点！
    if (Q.rear == p) {
        Q.rear = Q.front;
    }
    delete p;
    return OK;
}

// 获取队头元素，不删除
Status GetFront(LinkQueue Q, QElemType &e) {
    if (QueueEmpty(Q)) return ERROR;
    e = Q.front->next->data;
    return OK;
}

// 遍历队列，从头至尾输出
void QueueTraverse(LinkQueue Q) {
    if (QueueEmpty(Q)) {
        cout << "队列为空" << endl;
        return;
    }
    QNode *p = Q.front->next;
    while (p != NULL) {
        cout << p->data << " ";
        p = p->next;
    }
    cout << endl;
}

// 销毁队列，释放全部结点（包括头结点）
void DestroyQueue(LinkQueue &Q) {
    QNode *p, *q;
    p = Q.front;
    while (p != NULL) {
        q = p;
        p = p->next;
        delete q;
    }
    Q.front = Q.rear = NULL;
}

// main测试函数，和你之前循环队列、链栈的main风格对齐
int main() {
    LinkQueue Q;
    InitQueue(Q);
    int n;
    cin >> n;
    QElemType e;
    for (int i = 0; i < n; i++) {
        cin >> e;
        EnQueue(Q, e);
    }
    QueueTraverse(Q);

    QElemType front_e, e1, e2;
    GetFront(Q, front_e);
    cout << front_e << endl;

    DeQueue(Q, e1);
    QueueTraverse(Q);
    cout << e1 << endl;

    DeQueue(Q, e2);
    QueueTraverse(Q);
    cout << e2 << endl;

    DestroyQueue(Q);
    return 0;
}

