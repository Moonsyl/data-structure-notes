#include <iostream>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -1
#define MAXSIZE 100
typedef double SElemType;
typedef char SElemType_char;
typedef int Status;
typedef struct{
	SElemType *top;
	SElemType *base;
	int stacksize;
}SqStack;
typedef struct{
	SElemType_char *top;
	SElemType_char *base;
	int stacksize;
}SqStack_char;
Status InitStack(SqStack &S){
	S.base=new SElemType[MAXSIZE];
	if(!S.base) exit(OVERFLOW);
	S.top=S.base;
	S.stacksize=MAXSIZE;
	return OK;
}
Status Push(SqStack &S,SElemType e){
	if(S.top-S.base==S.stacksize) exit(OVERFLOW);
	*S.top++=e;
	return OK;
}
Status Pop(SqStack &S,SElemType &e){
	if(S.top==S.base) exit(OVERFLOW);
	e=*--S.top;
	return OK;
}
Status GetTop(SqStack S,SElemType &e){
	if(S.top==S.base) exit(OVERFLOW);
	e=*(S.top-1);
	return OK;
}
Status InitStack(SqStack_char &S){
	S.base=new SElemType_char[MAXSIZE];
	if(!S.base) exit(OVERFLOW);
	S.top=S.base;
	S.stacksize=MAXSIZE;
	return OK;
}
Status Push(SqStack_char &S,SElemType_char e){
	if(S.top-S.base==S.stacksize) exit(OVERFLOW);
	*S.top++=e;
	return OK;
}
Status Pop(SqStack_char &S,SElemType_char &e){
	if(S.top==S.base) exit(OVERFLOW);
	e=*--S.top;
	return OK;
}
Status GetTop(SqStack_char S,SElemType_char &e){
	if(S.top==S.base) exit(OVERFLOW);
	e=*(S.top-1);
	return OK;
}
int getPriority(char op){
	if(op=='*'||op=='/') return 2;
	if(op=='+'||op=='-') return 1;
	if(op=='(') return 0;
	return -1;
} 
double calc(double a, char op, double b){
    switch(op){
        case '+': return a+b;
        case '-': return a-b;
        case '*': return a*b;
        case '/': return a / b;
        default: return 0;
    }
}
int main(){
	SqStack numS;
	SqStack_char opS;
	char ch;
	InitStack(numS);InitStack(opS);
	while(cin>>ch){
		if(ch>='0'&&ch<='9'){
			int val=ch-'0';
			Push(numS,val);
		}else if(ch=='('){
			Push(opS,ch);
		}else if(ch==')'){
			char op;
			while(opS.top!=opS.base){
				GetTop(opS,op);
				if(op=='('){
					break;
				}
				double a,b,res;
				Pop(numS,b);
				Pop(numS,a);
				Pop(opS,op);
				res=calc(a,op,b);
				Push(numS,res);
			}
			Pop(opS,op);
		}else if(ch=='+'||ch=='-'||ch=='*'||ch=='/'){
			char topOp;
			while(opS.base!=opS.top){
				GetTop(opS,topOp);
				if(getPriority(ch)<=getPriority(topOp)){
					double b,a,res;
                    Pop(numS,b);
                    Pop(numS,a);
                    Pop(opS,topOp);
                    res = calc(a,topOp,b);
                    Push(numS,res);
				}else{
					break;
				}
			}
			Push(opS,ch); 
		}else if(ch=='='){
			char op;
            while(opS.base != opS.top){
                double b,a,res;
                Pop(numS,b);
                Pop(numS,a);
                Pop(opS,op);
                res = calc(a,op,b);
                Push(numS,res);
            }
            double ans;
            GetTop(numS, ans);
            cout << ans << endl;
            break;
		}
	}
	return 0;
}
