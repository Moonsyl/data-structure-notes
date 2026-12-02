#include <stdio.h>

int removeElement(int *nums, int numsSize, int val) //将移除元素后数组的长度作为函数值。

{
	int count=0;
	for(int i=0;i<numsSize;i++){
		if(nums[i]!=val){
			nums[count]=nums[i];
			count++;
		}
	}
	return count;
}

int main()

{

int nums[20]; 

int n;

int val;
scanf("%d",&n);
for(int i=0;i<n;i++){
	scanf("%d",&nums[i]);
}
scanf("%d",&val);
int a;

a = removeElement(nums, n, val);//
printf("%d\n",a);
for(int i=0;i<a;i++){
	printf("%d ",nums[i]);
}
return 0;

}
