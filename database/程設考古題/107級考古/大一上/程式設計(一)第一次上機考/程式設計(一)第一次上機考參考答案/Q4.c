/* Program for calculating park fee */

#include <stdio.h>
#include <stdlib.h>

int    Parking_time(int, int, int, int);
double Comp_Rate(char, int);

int main()
{
	char   vehicle;                                                           /* define type of vehicle */
	int    enter_hour, enter_min, leave_hour, leave_min;                      /* define enter/leave/stay total time */
	int    stay_total;
	double park_fee;                                                          /* define park fee */
	
	printf("Please input vehicle (C,T,B): \n");
	scanf("%c", &vehicle);
	
	
	printf("Please intput enter parking hours(0-24), enter parking minutes(0-60) : \n");
	scanf("%d %d", &enter_hour, &enter_min);
	
	printf("Please intput leave parking hours(0-24), leave parking minutes(0-60) : \n");
	scanf("%d %d", &leave_hour, &leave_min);
	
	stay_total  = Parking_time(enter_hour, enter_min, leave_hour, leave_min);
	park_fee    = Comp_Rate(vehicle, stay_total);
	
	printf("\nYour parking fee is %lf\n", park_fee);
	
	system("pause");
	return 0;	
}

/* calculating stay time */
int Parking_time(int  enter_hour, int enter_min, int leave_hour, int leave_min)
{
	int stay_hour, stay_min, stay_total;
	
	stay_hour  = leave_hour - enter_hour;
	stay_min   = leave_min - enter_min;
	stay_total = stay_hour * 60 + stay_min;                                       /* change to minutes */
	
	return stay_total;
}

/* calculating park fee */
double Comp_Rate(char vehicle, int stay_total)
{
	double park_fee;
	int    stay_hour, stay_min;
	
	stay_hour = stay_total / 60;                                                  
	stay_min  = stay_total % 60;
	
	if(stay_min > 0)
	{
		stay_hour = stay_hour + 1;
	}
	
	switch(vehicle)
	{
		case 'C':
		case 'c':
			if(stay_hour <= 3)
			{
				park_fee = 0.00;
			}
			else 
			{
				park_fee = 1.5 * (stay_hour - 3);
			}
			break;
		
		case 'B':
		case 'b':
			if(stay_hour <= 1)
			{
				park_fee = 2.00; 
			}
			else
			{
				park_fee = 2.00 + 3.7 * (stay_hour - 1); 
			}	
			break;
			
		case 'T':
		case 't':
			if(stay_hour <= 2)
			{
				park_fee = 1.00 * stay_hour; 
			}	
			else
			{
				park_fee = 2.00 + 2.3 * (stay_hour - 2); 
			}	
			break;
		
		default :
			printf("Input of the types of vehicle is error.");
	}
	
	return park_fee;
}
