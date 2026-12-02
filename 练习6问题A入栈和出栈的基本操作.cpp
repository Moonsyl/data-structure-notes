#include <iostream>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -1
#define MAXSIZE 1000
typedef int SElemType;
typedef int Status;
typedef struct{
	SElemType *base;
	SElemType *top;
	int stacksize;
}SqStack;
Status InitStack(SqStack &S){
	S.base=new SElemType[MAXSIZE];
	if(!S.base) exit(OVERFLOW);
	S.top=S.base;
	S.stacksize=MAXSIZE;
	return OK;
}
Status Push(SqStack &S,SElemType e){
	if(S.top-S.base==S.stacksize) return ERROR;
	*S.top++=e;
	return OK;
}
Status Pop(SqStack &S,SElemType &e){
	if(S.top==S.base) return ERROR;
	e=*--S.top;
	return OK;
}
int main(){
	int n;
	cin>>n; 
	SqStack S;
	InitStack(S);
	SElemType x,e;
	for(int i=0;i<n;i++){
		cin>>x;
		if(x!=-1){
			Push(S,x);
		}else{
			Status res = Pop(S,e);
            if(res == OK){
               cout<<e<<endl;
            }else{
               cout<<"³öÕ»Ê§°Ü"<<endl;
               break;
            }
		}
	}
	
	return 0;
}
