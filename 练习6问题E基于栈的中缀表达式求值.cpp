#include <iostream>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -1
#define MAXSIZE 100
typedef int Status;
typedef double SElemType;
typedef char SElemType_char;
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
Status InitStack_char(SqStack_char &S){
	S.base=new SElemType_char[MAXSIZE];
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
Status Push_char(SqStack_char &S,SElemType_char e){
	if(S.top-S.base==S.stacksize) exit(OVERFLOW);
	*S.top++=e;
	return OK;
}
Status Pop(SqStack &S,SElemType &e){
	if(S.top==S.base) exit(OVERFLOW);
	e=*--S.top;
	return OK;
}
Status Pop_char(SqStack_char &S,SElemType_char &e){
	if(S.top==S.base) exit(OVERFLOW);
	e=*--S.top;
	return OK;
}
Status GetTop(SqStack S,SElemType &e){
	if(S.top==S.base) exit(OVERFLOW);
	e=*(S.top-1);
	return OK;
}
Status GetTop_char(SqStack_char S,SElemType_char &e){
	if(S.top==S.base) exit(OVERFLOW);
	e=*(S.top-1);
	return OK;
}
int getPriority(char op){
    if(op == '*' || op == '/') return 2;
    if(op == '+' || op == '-') return 1;
    if(op == '(') return 0;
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
    SqStack numSt; 
    SqStack_char opSt;
    InitStack(numSt);
    InitStack_char(opSt);
    char ch;
    while(cin >> ch){
        if(ch >= '0' && ch <= '9'){
            int val = ch - '0';
            Push(numSt, val);
        }else if(ch == '('){
            Push_char(opSt, ch);
        }else if(ch == ')'){
            char op;
            while(opSt.base != opSt.top)
            {
                GetTop_char(opSt, op);
                if(op == '(')
                {
                    break;
                }
                double b,a,res;
                Pop(numSt,b);
                Pop(numSt,a);
                Pop_char(opSt,op);
                res = calc(a,op,b);
                Push(numSt,res);
            }
            Pop_char(opSt, op);
        }else if(ch == '+' || ch == '-' || ch == '*' || ch == '/'){
            char topOp;
            while(opSt.base != opSt.top)
            {
                GetTop_char(opSt, topOp);
                if(getPriority(ch) <= getPriority(topOp))
                {
                    double b,a,res;
                    Pop(numSt,b);
                    Pop(numSt,a);
                    Pop_char(opSt,topOp);
                    res = calc(a,topOp,b);
                    Push(numSt,res);
                }
                else
                {
                    break;
                }
            }
            Push_char(opSt, ch);
        }else if(ch == '='){
            char op;
            while(opSt.base != opSt.top){
                double b,a,res;
                Pop(numSt,b);
                Pop(numSt,a);
                Pop_char(opSt,op);
                res = calc(a,op,b);
                Push(numSt,res);
            }
            double ans;
            GetTop(numSt, ans);
            cout << ans << endl;
            break;
        }
    }
    return 0;
}

