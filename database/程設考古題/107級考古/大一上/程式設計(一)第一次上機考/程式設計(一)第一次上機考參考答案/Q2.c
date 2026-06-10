/* Program for the observed boiling point of a substance */

#include <stdio.h>
#include <stdlib.h>

int within_x_percent(int, int, int);

int main()
{
	int ref, data, x;                                                   /* define reference, data, percent */
	
	printf("Please enter the boiling point of a substance:\n");
	scanf("%d", &data);
		                          	
	/* search for substance */
	if(within_x_percent(100, data, 5))
	{
		printf("This is Water.\n");
	}
	else if(within_x_percent(357, data, 5))
	{
		printf("This is Mercury.\n");
	}
	else if(within_x_percent(1187, data, 5))
	{			
		printf("This is Copper.\n");
	}
	else if(within_x_percent(2193, data, 5))
	{			
		printf("This is Silver.\n");
	}			 
	else if(within_x_percent(2660, data, 5))
	{			
		printf("This is Gold.\n");
	}
	else
	{
		printf("Substance unknown!\n");
	}
	
	system("pause");
	return 0;	
}

/* determine substance with reference */
int within_x_percent(int ref, int data, int x)
{
	if((ref - (ref * x/100.0)) <= data && data <= (ref + (ref * x/100.0))) 
	{
		return 1;
	}
	else
	{
		return 0;
	}
}
