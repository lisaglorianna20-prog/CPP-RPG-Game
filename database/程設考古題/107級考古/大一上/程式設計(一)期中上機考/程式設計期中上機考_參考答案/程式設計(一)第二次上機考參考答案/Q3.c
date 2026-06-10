/*
 * Program for calculating employee's salary          Date:2014/11/10
 */
 
#include <stdio.h>
#include <stdlib.h>

void cleanBuffer();                                                         /* define clean function               */
void Comp_Salary(char, double, double, double *, double *);                 /* calculating salary                  */

int main()
{
    int    num;
    char   initName, gender;
    double workHour, pay, netSalary, paidTax;
    int    isNum;                                                           /* isNum is the validate value by scanf */
    int    inputData;                                                       /* used by 'for'                        */
    
    printf("Please input the number of your employees first : ");
    isNum = scanf("%d", &num);
    
    while(isNum != 1)
    {
            cleanBuffer();                                                  /* clean the buffe                      */
            
			printf("The type is not correct!\n");
            printf("\nPlease input the number of your employees first : ");
            
			isNum = scanf("%d", &num);              
    }
    
    for(inputData = 1; inputData <= num; inputData++)
    {
            printf("\n\nNo.%d employee data", inputData);
            
            /* input an initial name and determine its type */
            printf("\nPlease input an initial name(char) : ");
            scanf(" %c", &initName);
            
			cleanBuffer();                                                   /* clean other char                    */
            
            /* input gender and determine its type */
            printf("Please input gender('m'or'f') : ");
            scanf(" %c", &gender);
            while(gender != 'm' && gender != 'f')
            {
                  cleanBuffer();
                  
                  printf("The type is not correct!\n");                
                  printf("\nPlease input gender('m'or'f') : ");
                  scanf(" %c", &gender);            
            }
            
            /* input working hours and determine its range */
            printf("Please input working hours : ");
            isNum = scanf("%lf", &workHour);
            while(isNum != 1 || workHour > 80 || workHour <= 0)
            {
                  cleanBuffer();
                  
                  printf("The type is not correct!\n");                    
                  printf("\nPlease input working hours (1~80) : ");
                  
				  isNum = scanf("%lf", &workHour);            
            }
            
            /* input hour pay and determine its range */
            printf("Please input hour pay : ");
            isNum = scanf("%lf", &pay);
            while(isNum != 1 || 0 >= pay)
            {
                  cleanBuffer();
                  
                  printf("The type is not correct!\n");                 
                  printf("\nPlease input hour pay (pay>0): ");
                 
				  isNum = scanf("%lf", &pay);            
            }
            
            printf("\n\nNo.%d employee", inputData);
            printf("\nEmployee's name : %c\n", initName);
            
			Comp_Salary(gender, workHour, pay, &netSalary, &paidTax);
			
			printf("The Paid Tax is %.2f\n", paidTax);
            printf("The Net Salary is %.2f\n", netSalary);

    }
    
    system("pause");
    return 0;   
}

/* clean the buffer */
void cleanBuffer()
{
     char c = ' ';
     while(c != '\n')
     {
             scanf("%c", &c);
     }    
}

/* calculate the salary */
void Comp_Salary(char gender, double workHour, double pay, double *netSalary, double *paidTax)
{
     double salary, bonus, taxRate;
     
	 /* determine the workHour's range */ 
     if(40 <= workHour && workHour < 60)
     {
           salary = 39 * pay + (workHour - 39) * 2 * pay;
           printf("The salary is %.2f\n", salary);        
     }
     else if(workHour >= 60)
     {
           salary = 39 * pay + (59 - 39) * 2 * pay + (workHour - 59) * 3 * pay;
           printf("The salary is %.2f\n", salary);
     }
     else
     {
           salary = workHour * pay;
           printf("The salary is %.2f\n", salary);
     }
     
     /* determine the gender */ 
     switch(gender)
     {
             case 'F':
             case 'f':
                  bonus   = 200;
                  taxRate = 0.06;
                  *netSalary = salary * (1 - taxRate) + bonus;
                  *paidTax   = salary * taxRate;
                  
                  printf("The Bonus is %.2f\n", bonus);                  
                  printf("The Tax Rate is %.2f\n", taxRate);                  
                  break;
                  
             case 'M':
             case 'm':
                  bonus   = 100;
                  taxRate = 0.08;
                  *netSalary = salary * (1 - taxRate) + bonus;
                  *paidTax   = salary * taxRate;
                  
                  printf("The Bonus is %.2f\n", bonus);                  
                  printf("The Tax Rate is %.2f\n", taxRate);
                  break;
             
             default:
				  printf("The gender is error.");
     }                      
}
