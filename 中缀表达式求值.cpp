#include <iostream>
using namespace std;
#define OK 1
#define ERROR 0
#define OVERFLOW -2
#define MAXSIZE 100
typedef int SElemType;
typedef char SElemType1;
typedef int Status;
typedef struct{
	SElemType *top;
	SElemType *base;
	int stacksize;
}SqStack;
typedef struct{
	SElemType1 *top;
	SElemType1 *base;
	int stacksize;
}SqStacks;
Status InitStack(SqStack &S){
	S.base=new SElemType[MAXSIZE];
	if(!S.base) exit(OVERFLOW);
	S.top=S.base;
	S.stacksize=MAXSIZE;
	return OK;
}
Status InitStacks(SqStacks &S){
	S.base=new SElemType1[MAXSIZE];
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
Status Pushs(SqStacks &S,SElemType1 e){
	if(S.top-S.base==S.stacksize) return ERROR;
	*S.top++=e;
	return OK;
}
Status Pop(SqStack &S,SElemType &e){
	if(S.top==S.base) return ERROR;
	e=*--S.top;
	return OK;
}
Status Pops(SqStacks &S,SElemType1 &e){
	if(S.top==S.base) return ERROR;
	e=*--S.top;
	return OK;
}
Status GetTops(SqStacks &S,SElemType1 &e){
	if(S.top==S.base) return ERROR;
	e=*(S.top-1);
	return OK;
}
Status GetTop(SqStack &S,SElemType &e){
	if(S.top==S.base) return ERROR;
	e=*(S.top-1);
	return OK;
}
int Priority(char ch){
	if(ch=='+'||ch=='-') return 1;
	if(ch=='*'||ch=='/') return 2;
	if(ch == '(') return 0;
    return -1;
}
int Jisuan(int a,char ch,int b){
	if(ch=='+') return a+b;
	if(ch=='-') return a-b;
	if(ch=='*') return a*b;
	if(ch=='/') return a/b;
	return 0;
}
int result(string s){
	int ans;
	SqStack num;
	SqStacks str;
	InitStack(num);InitStacks(str);
	for(int i=0;s[i]!='\0';i++){
		if(s[i]>='0'&&s[i]<='9'){
			Push(num,s[i]-'0');
		}else if(s[i]=='('){
			Pushs(str,s[i]);
		}else if(s[i]==')'){
			char t;
			Pops(str,t);
			while(t!='('){
			int a,b,rs;
			Pop(num,b);
			Pop(num,a);
			rs=Jisuan(a,t,b);
			Push(num,rs);
			Pops(str,t);
			}
			
		}else if(s[i]=='+'||s[i]=='-'||s[i]=='*'||s[i]=='/'){
			char c;
			while(str.top!=str.base&&Priority(*(str.top-1))>=Priority(s[i])){
				int a,b,rs;
				Pop(num,b);
				Pop(num,a);
				Pops(str,c);
				rs=Jisuan(a,c,b);
				Push(num,rs);
			}
				Pushs(str,s[i]);
		}
		
	}
	while(str.base!=str.top){
			char op;
    int b,a,res;
    Pop(num,b);
    Pop(num,a);
    Pops(str,op);
    res = Jisuan(a,op,b);
    Push(num,res);
		}
	GetTop(num,ans);
	return ans;
}
int main() {
    cout << "2*3+4/2= " << result("2*3+4/2") << endl;
    cout << "(1+2)*3= " << result("(1+2)*3") << endl;
    cout << "1-6/2= " << result("1-6/2") << endl;
    cout << "2+3*4= " << result("2+3*4") << endl;
    cout << "((2+3)*4-5)/7= " << result("((2+3)*4-5)/7") << endl;
    return 0;
}
