#include <stdio.h>
#include <stdlib.h>
#define MAXSIZE 100
typedef struct BiTNode {
    char data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;
int priority(char op) {
    if(op == '(') return 0;
    if(op == '+' || op == '-') return 1;
    if(op == '*' || op == '/') return 2;
    return -1;
}
BiTree CreateNode(char ch) {
    BiTree p = (BiTree)malloc(sizeof(BiTNode));
    p->data = ch;
    p->lchild = p->rchild = NULL;
    return p;
}
BiTree BuildExpTree(char *s) {
    BiTree nodeStack[MAXSIZE];
    char opStack[MAXSIZE];
    int topNode = -1, topOp = -1;
    int i = 0;
    char ch;
    while((ch = s[i++]) != '=') {
        if(ch >= '0' && ch <= '9') {
            nodeStack[++topNode] = CreateNode(ch);
        } else if(ch == '(') {
            opStack[++topOp] = ch;
        } else if(ch == ')') {
            while(opStack[topOp] != '(') {
                BiTree root = CreateNode(opStack[topOp--]);
                root->rchild = nodeStack[topNode--];
                root->lchild = nodeStack[topNode--];
                nodeStack[++topNode] = root;
            }
            topOp--;
        } else if(ch == '+' || ch == '-' || ch == '*' || ch == '/') {
            while(topOp != -1 && priority(opStack[topOp]) >= priority(ch)) {
                BiTree root = CreateNode(opStack[topOp--]);
                root->rchild = nodeStack[topNode--];
                root->lchild = nodeStack[topNode--];
                nodeStack[++topNode] = root;
            }
            opStack[++topOp] = ch;
        }
    }
    while(topOp != -1) {
        BiTree root = CreateNode(opStack[topOp--]);
        root->rchild = nodeStack[topNode--];
        root->lchild = nodeStack[topNode--];
        nodeStack[++topNode] = root;
    }
    return nodeStack[topNode];
}
int Calculate(BiTree T) {
    if(T->lchild == NULL && T->rchild == NULL) {
        return T->data - '0';
    }
    int L = Calculate(T->lchild);
    int R = Calculate(T->rchild);
    switch(T->data) {
        case '+': return L + R;
        case '-': return L - R;
        case '*': return L * R;
        case '/': return L / R;
        default: return 0;
    }
}
void FreeTree(BiTree T) {
    if(T == NULL) return;
    FreeTree(T->lchild);
    FreeTree(T->rchild);
    free(T);
}
int main() {
    char buf[MAXSIZE];
    while(scanf("%s", buf) != EOF) {
        if(buf[0] == '=' && buf[1] == '\0') {
            break;
        }
        BiTree root = BuildExpTree(buf);
        int res = Calculate(root);
        printf("%d\n", res);
        FreeTree(root);
    }
    return 0;
}

