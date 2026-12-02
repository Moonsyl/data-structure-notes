#include<stdio.h> 
union var{ 

        long int l; 

        float f; 

}; 

void show_float(float x)

{

       var v;

       v.f = x;

       printf("%f=0x%x\n",v.f,v.l);

}

int main()

{

       float x = 0.75,y = -65.25;

       show_float(x);

       show_float(y);

       float z = x + y;

       show_float(z);

       return 0;

}
