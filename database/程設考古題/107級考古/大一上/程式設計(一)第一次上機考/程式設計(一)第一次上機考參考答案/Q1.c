/* Program for three floating points calculation  */

#include <stdio.h>
#include <stdlib.h>
    
double findMax(double, double, double);
double avgABC(double, double, double);

int main() 
{
	double a, b, c, temp, max, avg;                                   /* define a, b, c, temp, maximum, average */      

	FILE *fp;                                                         /* define file */
	
	printf("Please iuput three values : \n");                         /* user's value */ 
	scanf("%lf  %lf  %lf", &a, &b, &c);
	printf("\nUser input       : a=%lf, b=%lf, c=%lf", a, b, c);
	
	/* output file */
	fp = fopen("output.dat", "w");                                     /* open file pointer, "w" is wirte */
	fprintf(fp,"User input a=%.2lf,b=%.2lf,and c=%.2lf \n\nThe maximum value is %.2lf \n\nThe average values is %.2lf",
	         a,
			 b,
			 c,
			 findMax(a, b, c),
			 avgABC(a, b, c));
	
	/* switch a and b */
	temp = a;
	a    = b;
	b    = temp;
	
	printf("\nSwitch a and b   : a=%lf, b=%lf, c=%lf\n", a, b, c);
	
	system("pause");                                                   /* file建立後打開沒資料，按enter之後才會出現 */ 
	return 0;
}

/* find maximum value of the three values */
double findMax(double a, double b, double c)
{
	double max;
	
	if(a > b && a > c)
	{
		max = a;
	}
	else if (b > c)
	{
		max = b; 
	}
	else
	{
		max = c;
	}
	 	
	return max;
}

/* calculate average of the three values */  
double avgABC(double a, double b, double c)
{
	double avg;
	
	avg = (a + b + c) / 3;
	
	return avg;
}
