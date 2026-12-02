#include <stdio.h>

struct Student

{  
char name[20];
char id[20];
int computer,english;
};

int main()

{

struct Student stu;
scanf("%s%s%d%d",stu.name,stu.id,&stu.computer,&stu.english);
int totalScore; //×Ü·Ö
totalScore=stu.computer+stu.english;
printf("%s %s %d",stu.name,stu.id,totalScore);
return 0;

}



