#include <stdio.h>

struct Student

{  
char name[20];
int id;
int computer;
int english;
};

int main()

{
int n; 
struct Student stu[10];
int totalScore[10]; //×Ü·Ö
scanf("%d",&n);
for(int i=0;i<n;i++){
	scanf("%s%d%d%d",stu[i].name,&stu[i].id,&stu[i].computer,&stu[i].english);
	totalScore[i]=stu[i].computer+stu[i].english;
}
for(int i=0;i<n;i++){
	printf("%s %d %.2f\n",stu[i].name,stu[i].id,totalScore[i]*1.0);
}

return 0;

}




