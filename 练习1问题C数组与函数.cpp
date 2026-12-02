#include <stdio.h>

void lineMax(int m, int n, int a[10][10], int *b);

int main()

{

int a[10][10];

int b[10]; //存放矩阵每行的最大值

int m,n; // m,n分别为二维数组的行数和列数
scanf("%d%d",&m,&n);
for(int i=0;i<m;i++){
	for(int j=0;j<n;j++){
		scanf("%d",&a[i][j]);
	}
}
lineMax(m,n,a,b);
for(int i=0;i<m;i++){
	printf("%d\n",b[i]);
}
return 0;

}

void lineMax(int m, int n, int a[10][10], int *b)
{
	int count=0;
	for(int i=0;i<m;i++){
		int max=-100000;
		for(int j=0;j<n;j++){
			if(a[i][j]>=max){
				max=a[i][j];
			}
		}
		b[count]=max;
		count++;
	}
}

