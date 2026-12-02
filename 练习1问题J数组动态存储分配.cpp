#include <stdio.h>
#include <malloc.h>
int Max(int b[],int n){
	int max=b[0];
	for(int i=1;i<n;i++){
		if(b[i]>max){
			max=b[i];
		}
	}
	return max;
}
int main(){
	int n;
	scanf("%d",&n);
	int *base;
	base=(int *)malloc(n*sizeof(int));
	for(int i=0;i<n;i++){
		scanf("%d",&base[i]);
	}
	int max=Max(base,n);
	printf("%d",max);
	return 0;
}
