#include <stdio.h>
#include <cstdlib>

/* Program for observing boiling point of substance */

int within_x_percent(int, int, int);

int main()
{
    int ref_Value, data_Value, pct_Value, isRange;
    
    printf("Please enter the value of a reference, a data, a percentage \n");
    scanf("%d %d %d", &ref_Value, &data_Value, &pct_Value);
    
    isRange = within_x_percent(ref_Value, data_Value, pct_Value);
    
    switch(ref_Value)
    {
        case 100:
            if(isRange)
                printf("The substance is Water \n");
            else
                printf("Substance unknown \n");
            break; 
        case 357:
            if(isRange)
                printf("The substance is Mercury \n");
            else
                printf("Substance unknown \n");
            break; 
        case 1187:
            if(isRange)
                printf("The substance is Copper \n");
            else
                printf("Substance unknown \n");
            break; 
        case 2193:
            if(isRange)
                printf("The substance is Silver \n");
            else
                printf("Substance unknown \n");
            break; 
        case 2660:
            if(ref_Value)
                printf("The substance is Gold \n");
            else
                printf("Substance unknown \n");
            break; 
        default:
                printf("Input of the Substance is error \n");
            break;
    }
    
    system("pause");    
    return 0;
}


int within_x_percent(int rv, int dv, int pv)
{
    double p = pv * 0.01; 
    
    if((rv - rv * p) < dv && (rv + rv * p) > dv)
        return 1;
    else 
        return 0;
}
