#include <iostream>
using namespace std;
#define MaxSize 100
typedef int ElemType;
typedef struct{
    ElemType data[MaxSize];
    int length;
}SqList;

//初始化顺序表
void InitSqList(SqList &L){
    L.length = 0;
}

//尾部插入元素
void SqListInsert(SqList &L,ElemType x){
    if(L.length >= MaxSize) return;
    L.data[L.length++] = x;
}

//打印顺序表
void PrintSqList(SqList L){
    for(int i=0;i<L.length;i++){
        cout<<L.data[i]<<" ";
    }
    cout<<endl;
}

//核心算法：删除所有等于item的元素
void DeleteItem(SqList &A, ElemType item){
    int k = 0;
    for(int i = 0; i < A.length; i++){
        if(A.data[i] != item){
            A.data[k] = A.data[i];
            k++;
        }
    }
    A.length = k;
}

int main(){
    SqList A;
    InitSqList(A);
    SqListInsert(A,2);
    SqListInsert(A,5);
    SqListInsert(A,2);
    SqListInsert(A,7);
    SqListInsert(A,2);
    cout<<"删除前：";
    PrintSqList(A);
    DeleteItem(A,2); //删除所有值=2的元素
    cout<<"删除后：";
    PrintSqList(A);
    return 0;
}

