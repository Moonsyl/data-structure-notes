#include <iostream>
#include <string>
#include <stack>
#include <cctype>
using namespace std;

/* 运算符优先级：* / 高于 + - */
int Priority(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

/* 二元运算：a 为左操作数，b 为右操作数 */
double Calc(double a, double b, char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return a / b;
    }
    return 0;
}

/* ========== 一、中缀表达式直接求值（操作数栈 + 运算符栈） ========== */
double EvalInfix(const string &expr) {
    stack<double> num;
    stack<char> op;
    int n = expr.size();

    for (int i = 0; i < n; i++) {
        char c = expr[i];
        if (c == ' ') continue;

        if (isdigit(c) || c == '.') {          // 读入一个数（支持小数）
            double val = 0;
            int dot = 0;
            double frac = 0.1;
            while (i < n && (isdigit(expr[i]) || expr[i] == '.')) {
                if (expr[i] == '.') { dot = 1; i++; continue; }
                if (!dot) val = val * 10 + (expr[i] - '0');
                else      val += (expr[i] - '0') * frac, frac *= 0.1;
                i++;
            }
            i--;
            num.push(val);
        } else if (c == '(') {
            op.push(c);
        } else if (c == ')') {
            while (op.top() != '(') {
                char o = op.top(); op.pop();
                double b = num.top(); num.pop();
                double a = num.top(); num.pop();
                num.push(Calc(a, b, o));
            }
            op.pop();                          // 弹出 '('
        } else {                               // + - * /
            while (!op.empty() && op.top() != '(' &&
                   Priority(op.top()) >= Priority(c)) {
                char o = op.top(); op.pop();
                double b = num.top(); num.pop();
                double a = num.top(); num.pop();
                num.push(Calc(a, b, o));
            }
            op.push(c);
        }
    }

    while (!op.empty()) {                      // 清空运算符栈
        char o = op.top(); op.pop();
        double b = num.top(); num.pop();
        double a = num.top(); num.pop();
        num.push(Calc(a, b, o));
    }
    return num.top();
}

/* ========== 二、后缀表达式求值（仅操作数栈） ========== */
double EvalPostfix(const string &expr) {
    stack<double> num;
    int n = expr.size();

    for (int i = 0; i < n; i++) {
        char c = expr[i];
        if (c == ' ') continue;

        if (isdigit(c) || c == '.') {          // 读入一个数
            double val = 0;
            int dot = 0;
            double frac = 0.1;
            while (i < n && (isdigit(expr[i]) || expr[i] == '.')) {
                if (expr[i] == '.') { dot = 1; i++; continue; }
                if (!dot) val = val * 10 + (expr[i] - '0');
                else      val += (expr[i] - '0') * frac, frac *= 0.1;
                i++;
            }
            i--;
            num.push(val);
        } else {                               // 运算符
            double b = num.top(); num.pop();
            double a = num.top(); num.pop();
            num.push(Calc(a, b, c));
        }
    }
    return num.top();
}

int main() {
    cout << "中缀 2*3+4/2       = " << EvalInfix("2*3+4/2") << endl;
    cout << "中缀 (1+2)*3       = " << EvalInfix("(1+2)*3") << endl;
    cout << "中缀 10-6/2        = " << EvalInfix("10-6/2") << endl;
    cout << "中缀 2+3*4-5/2     = " << EvalInfix("2+3*4-5/2") << endl;
    cout << "中缀 ((2+3)*4-5)/7 = " << EvalInfix("((2+3)*4-5)/7") << endl;

    cout << "后缀 3 4 + 2 * 7 / = " << EvalPostfix("3 4 + 2 * 7 /") << endl;
    cout << "后缀 2 3 * 4 2 / + = " << EvalPostfix("2 3 * 4 2 / +") << endl;
    return 0;
}

