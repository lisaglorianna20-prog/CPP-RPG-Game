/*
 * Program for separating a number        Date:2014/11/10
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void separate(double, char *, int *, double *);                                 /* define separate function         */

int main()
{
    FILE   *inp;                                                                /* pointer to input file            */
    
    int    input_status;                                                        /* validate number return by fscanf */
    double item;                                                                /* store number of pointer          */
   
    char   sign;                                                                /* sign of number                   */
    int    whole;                                                               /* whole part of number             */       
    double fract;                                                               /* fraction part og number          */

    /* open file */
    inp = fopen("number.txt", "r");
    
    /* read each item and determine the number not yet to read */ 
    input_status = fscanf(inp, "%lf", &item);    
    while(input_status != EOF)
    {                
          separate(item, &sign, &whole, &fract); 
                 
          printf("\nThe number is   : %.2f", item);
          printf("\nThe sign is     : %c", sign);
          printf("\nThe whole is    : %d", whole);
          printf("\nThe fraction is : %.2f\n", fract);
                
          input_status = fscanf(inp, "%lf", &item);                         
    }
    
    /* close file */
    fclose(inp);
    
	system("pause");
    return 0;       
}

/* separate the number */
void separate(double fileNum, char *signp, int *wholep, double *fractp)
{
     double magnitude;
     
     /* determine the number is positive or negative */
     if(fileNum < 0)
     {
            *signp = '-';           
     }
     else if (fileNum == 0)
     {
            *signp = ' ';
     }
     else
     {
            *signp = '+';
     }     
     
     magnitude = fabs(fileNum);                                                 /* change to absolute value */
     *wholep   = floor(magnitude);                                              /* ¢| magnitude ¢}           */ 
     *fractp   = magnitude - *wholep;                                           /* get the fraction         */            
}
