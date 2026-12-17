#include <iostream>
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
}SqList;
Status InitList(SqList &L){
	L.elem=new ElemType[MAXSIZE];
	if(!L.elem) exit(OVERFLOW);
	L.length=0;
	return OK;
}
Status ListInsert(SqList &L,int i,ElemType e){
	if(i<1||i>L.length+1) return ERROR;
	for(int j=L.length-1;j>=i-1;j--){
		L.elem[j+1]=L.elem[j];
	}
	L.elem[i-1]=e;
	L.length++;
	return OK;
}
Status ListDelete(SqList &L,int i,ElemType &e){
	if(i<1||i>L.length) return ERROR;
	e=L.elem[i-1];
	for(int j=i;j<L.length;j++){
		L.elem[j-1]=L.elem[j];
	}
	L.length--;
	return OK;
}
Status GetElem(SqList L,int i,ElemType &e){
	if(i<1||i>L.length) return ERROR;
	e=L.elem[i-1];
	return OK;
}
int LocateElem(SqList L,ElemType e){
	for(int i=0;i<L.length;i++){
		if(L.elem[i]==e){
			return i+1;
		}
	}
	return 0;
}
void ReverseList(SqList &L){
	ElemType e;
	int i=0,j=L.length-1;
	while(i<j){
		e=L.elem[i];
		L.elem[i]=L.elem[j];
		L.elem[j]=e;
		i++;j--;
	}
}
void DelAllX(SqList &L,ElemType x){
	int k=0;
	for(int i=0;i<L.length;i++){
		if(L.elem[i]!=x){
			L.elem[k++]=L.elem[i];
		}
	}
	L.length=k;
}
Status MergeList(SqList La,SqList Lb,SqList &Lc){
	if(La.length+Lb.length>MAXSIZE) return ERROR;
	int i=0,j=0,k=0;
	while(i<La.length&&j<Lb.length){
		if(La.elem[i]<=Lb.elem[j]){
			Lc.elem[k++]=La.elem[i++];
		}else{
			Lc.elem[k++]=Lb.elem[j++];
		}
	}
	while(i<La.length){
		Lc.elem[k++]=La.elem[i++];
	}
	while(j<Lb.length){
		Lc.elem[k++]=Lb.elem[j++];
	}
	Lc.length=k;
	return OK;
}
void DelSame(SqList &L){
	if(L.length<=1) return;
	int k=1;
	for(int i=1;i<L.length;i++){
		if(L.elem[i]!=L.elem[k-1]){
			L.elem[k++]=L.elem[i];
		}
	}
	L.length=k;
}
void PrintList(SqList L){
	for(int i=0;i<L.length;i++){
		cout<<L.elem[i]<<" ";
	}
	cout<<endl;
}
int main() {
    SqList L, La, Lb, Lc;
    ElemType e;
    Status st;
    int pos;
    InitList(L);
    InitList(La);
    InitList(Lb);
    InitList(Lc);
    cout << "===== 测试 ListInsert =====" << endl;
    ListInsert(L, 1, 5);
    ListInsert(L, 2, 3);
    ListInsert(L, 3, 5);
    ListInsert(L, 4, 7);
    ListInsert(L, 5, 9);
    cout << "插入后 L：";
    PrintList(L);
    cout << "\n===== 测试 GetElem =====" << endl;
    st = GetElem(L, 3, e);
    if (st == OK)
        cout << "第 3 个元素是：" << e << endl;
    else
        cout << "位置非法" << endl;
    cout << "\n===== 测试 LocateElem =====" << endl;
    pos = LocateElem(L, 5);
    if (pos != 0)
        cout << "元素 5 第一次出现在位置：" << pos << endl;
    else
        cout << "没有找到" << endl;
    cout << "\n===== 测试 ListDelete =====" << endl;
    st = ListDelete(L, 2, e);
    if (st == OK)
    {
        cout << "删除位置 2 的元素：" << e << endl;
        cout << "删除后 L：";
        PrintList(L);
    }
    cout << "\n===== 测试 ReverseList =====" << endl;
    ReverseList(L);
    cout << "逆置后 L：";
    PrintList(L);
    ReverseList(L);
    cout << "\n===== 测试 DelAllX 删除所有 5 =====" << endl;
    DelAllX(L, 5);
    cout << "删除所有 5 后 L：";
    PrintList(L);
    cout << "\n===== 测试 MergeList 有序合并 =====" << endl;
    ListInsert(La, 1, 1);
    ListInsert(La, 2, 4);
    ListInsert(La, 3, 6);
    ListInsert(Lb, 1, 2);
    ListInsert(Lb, 2, 5);
    ListInsert(Lb, 3, 7);
    cout << "La："; PrintList(La);
    cout << "Lb："; PrintList(Lb);
    MergeList(La, Lb, Lc);
    cout << "合并后 Lc："; PrintList(Lc);
    cout << "\n===== 测试 DelSame 有序去重 =====" << endl;
    SqList Lsame;
    InitList(Lsame);
    ListInsert(Lsame, 1, 2);
    ListInsert(Lsame, 2, 2);
    ListInsert(Lsame, 3, 3);
    ListInsert(Lsame, 4, 3);
    ListInsert(Lsame, 5, 3);
    cout << "去重前："; PrintList(Lsame);
    DelSame(Lsame);
    cout << "去重后："; PrintList(Lsame);
    return 0;
}

