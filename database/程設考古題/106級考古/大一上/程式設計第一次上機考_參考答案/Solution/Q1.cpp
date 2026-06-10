#include <stdio.h>
#include <cstdlib>
#include <math.h>

/* Program for calculatint root of Quadrtatic Equation(ax^2 + bx + c = 0) */


double Discri(int, int, int);

int main()
{
    int quad_Coefficient, mono_Coefficient, cont;
    double discri_Value , fir_Root, sec_Root;
    
    printf("Please enter the values of a, b, and c \n");
    scanf("%d %d %d", &quad_Coefficient, &mono_Coefficient, &cont);
    
    if(quad_Coefficient == 0 && mono_Coefficient == 0) 
        printf("No solution \n"); 
    else if(quad_Coefficient == 0)
    {
        fir_Root = (double)-cont / mono_Coefficient; 
        printf("Only one root : %f \n", fir_Root);
    }
    else 
    {
         discri_Value = Discri(quad_Coefficient, mono_Coefficient, cont);
         
         if(discri_Value < 0)
             printf("NO real roots \n");
         else
         {
             printf("Roots of quadratic equation are : \n");
             
             fir_Root = (double)(-mono_Coefficient + sqrt(discri_Value)) / (2 * quad_Coefficient);
             sec_Root = (double)(-mono_Coefficient - sqrt(discri_Value)) / (2 * quad_Coefficient);    
                    
             printf("First  Root x1= %f \n", fir_Root);
             printf("Second Root x2= %f \n", sec_Root);
         }
    }
    
    system("pause");   
    return 0;
}

double Discri(int a, int b, int c)
{
       return (double)(b * b - 4 * a * c);  
}
