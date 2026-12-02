#include <iostream>
#include <cstdlib>
using namespace std;

#define OK 1
#define ERROR 0
#define OVERFLOW -1
#define MAXSIZE 100

typedef int ElemType;
typedef int Status;

typedef struct {
    ElemType *elem;
    int length;
} SqList;

Status InitList(SqList &L) {
    L.elem = new ElemType[MAXSIZE];
    if (!L.elem) exit(OVERFLOW);
    L.length = 0;                 // 必须初始化长度
    return OK;
}

/* 有序表插入 e，保持递增 */
Status Insert(SqList &L, ElemType e) {
    if (L.length >= MAXSIZE) return ERROR;   // 表满保护

    int i = 0;
    while (i < L.length && L.elem[i] < e) {
        i++;
    }
    for (int j = L.length - 1; j >= i; j--) {
        L.elem[j + 1] = L.elem[j];
    }
    L.elem[i] = e;
    L.length++;
    return OK;
}

/* 输出顺序表 */
void PrintList(SqList L) {
    for (int i = 0; i < L.length; i++) {
        cout << L.elem[i] << " ";
    }
    cout << endl;
}

int main() {
    SqList L;
    InitList(L);

    // 测试：乱序插入，观察表始终保持递增
    int test[] = {5, 2, 8, 1, 9, 3, 7};
    int n = sizeof(test) / sizeof(test[0]);

    cout << "依次插入：";
    for (int i = 0; i < n; i++) {
        cout << test[i] << " ";
        Insert(L, test[i]);
    }
    cout << endl;

    cout << "有序表结果：";
    PrintList(L);

    // 测试插入重复元素、表头、表尾
    Insert(L, 3);   // 重复值
    Insert(L, 0);   // 插到表头
    Insert(L, 10);  // 插到表尾
    cout << "再插入 3、0、10 后：";
    PrintList(L);

    cout << "当前表长：" << L.length << endl;

    delete[] L.elem;   // 释放内存
    return 0;
}
