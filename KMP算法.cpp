#include <iostream>
#include <cstring>
using namespace std;
#define MAXSIZE 100
typedef struct{
	char ch[MAXSIZE+1];
	int length;
}SString;
void get_next(SString T,int next[]){
	int j=0;
	next[1]=0;
	int i=1;
	while(i<T.length){
		if(j==0||T.ch[i]==T.ch[j]){
			i++;j++;next[i]=j;
		}else{
			j=next[j];
		}
	}
}
int Index_BF(SString S,SString T,int pos){
	if(pos<1||pos>S.length) return 0;
	int i=pos,j=1;
	while(i<=S.length&&j<=T.length){
		if(S.ch[i]==T.ch[j]){
			i++;j++;
		}else{
			i=i-j+2;
			j=1;
		}
	}
	if(j>T.length) return i-T.length;
	return 0;
}
int Index_KMP(SString S,SString T,int pos,int next[]){
	if(pos<1||pos>S.length) return 0;
	int i=pos;
	int j=1;
	while(i<=S.length&&j<=T.length){
		if(j==0||S.ch[i]==T.ch[j]){
			i++;j++;
		}
		else{
			j=next[j];
		}
	}
	if(j>T.length) return i-T.length;
	return 0;
}
void StrAssign(SString &S,const char str[]){
	int n=strlen(str);
	S.length=n;
	for(int k=1;k<=n;k++){
		S.ch[k]=str[k-1];
	}
}
int main() {
    SString S, T;
    char s[MAXSIZE + 1], t[MAXSIZE + 1];
    cout << "请输入主串 S: ";
    cin >> s;
    cout << "请输入模式串 T: ";
    cin >> t;
    StrAssign(S, s);
    StrAssign(T, t);
    int next[MAXSIZE + 1];
    get_next(T, next);
    cout << "next 数组: ";
    for (int k = 1; k <= T.length; k++)
        cout << next[k] << " ";
    cout << endl;
    int posKMP = Index_KMP(S, T, 1, next);
    if (posKMP)
        cout << "[KMP] 匹配成功，子串起始位置 = " << posKMP << endl;
    else
        cout << "[KMP] 匹配失败，主串中不存在该子串" << endl;
    int posBF = Index_BF(S, T, 1);
    if (posBF)
        cout << "[BF] 匹配成功，子串起始位置 = " << posBF << endl;
    else
        cout << "[BF] 匹配失败，主串中不存在该子串" << endl;

    return 0;
}

