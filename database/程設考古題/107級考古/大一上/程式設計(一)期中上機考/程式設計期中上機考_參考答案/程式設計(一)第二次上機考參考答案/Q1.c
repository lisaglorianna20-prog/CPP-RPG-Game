/*
 * Program for sorting three real numbers    Date:2014/11/10
 */
 
#include <stdio.h>
#include <stdlib.h>

void order(double *, double *);                                               /* define order function             */ 
void cleanBuffer();                                                           /* define clean function             */

int main()
{
    double num1, num2, num3;                                                  /* number1, number2, number3         */
    int    input_status;                                                      /* input validate number             */
    
    printf("Please input three real numbers :\n");                            
    input_status = scanf("%lf %lf %lf", &num1, &num2, &num3);                 /* validate number returned by scanf */
  
    /* re-input the real number */
    while(input_status != 3)                                                  
    {                                                                         
          cleanBuffer();                                                      /* call clean function               */
                                 
          printf("The type of input is not correct! \nPlease input three real number again.\n");
                    
          input_status = scanf("%lf %lf %lf", &num1, &num2, &num3);                                      
    }
    
    /* sort these three numbers */
    order(&num1, &num2);
    order(&num1, &num3);
    order(&num2, &num3);
    
    printf("\nThe numbers in ascending order are : \n%.2f, %.2f, %.2f\n", num1, num2, num3);
    
    system("pause");
    return 0;   
}

/* sort *smp and *lgp */
void order(double *smp, double *lgp)
{
    double temp;
    
    if(*smp > *lgp)
    {
            temp = *smp;                                                      /* smp's content -> temp               */
            *smp = *lgp;                                                      /* lgp's content -> smp's content      */
            *lgp = temp;                                                      /* temp's content -> lgp's content     */
    }
}

/* clean buffer */
void cleanBuffer()
{
    char c = ' ';
    
    /* load character of the buffer into variable c */
    while(c != '\n')                                                          /* continue while input is Enter       */ 
    {
            scanf("%c", &c);
    } 
}

