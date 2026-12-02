#include <stdio.h>
long fac(int x);
int main(){
	int n;
	scanf("%d",&n); 
	long k;
	k=fac(n);
	printf("%d",k);
	return 0;
}
long fac(int x){
	if(x==1)
	 return 1;
	return x*fac(x-1);
}
