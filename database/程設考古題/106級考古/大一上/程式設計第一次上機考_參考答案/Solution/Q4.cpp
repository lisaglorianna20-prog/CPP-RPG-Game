#include <stdio.h>
#include <cstdlib>

/* Program for Calculating the parking fee for customers */ 

int Parking_time(int, int, int, int);
double Comp_Rate(char, int);

int main()
{
    char vehicle;
    int enter_Hour, enter_Minute;
    int lea_Hour, lea_Minute;
    int stay_Time;
    double park_Fee;
    
    printf("Please enter the type of vehicle is : ");
    scanf("%c", &vehicle);
    printf("Please enter the entering hours and minutes is : ");
    scanf("%d%d", &enter_Hour, &enter_Minute);
    printf("Please enter the leaing hours and minutes is : ");
    scanf("%d%d", &lea_Hour, &lea_Minute);
    
    if(lea_Hour >= enter_Hour)
    {
        stay_Time = Parking_time(enter_Hour, enter_Minute, lea_Hour, lea_Minute);
        park_Fee = Comp_Rate(vehicle, stay_Time);
    
        printf("The total parking fee of a vehicle is : %f \n", park_Fee);
    }
    else
        printf("Input time is error");
        
    system("pause");
    return 0;
}

int Parking_time(int eh, int em, int lh, int lm)
{
    return (lh * 60 + lm) - (eh * 60 + em);     
}

double Comp_Rate(char v, int st)
{
    double fir_Park_Fee;
    double sec_Park_Fee;
    double tol_Park_Fee;
    
    int stay_Hour = st / 60;
    int stay_Minute = st % 60;
    
    if(stay_Minute > 0){stay_Hour = stay_Hour + 1;}
    
    switch(v)
    {
        case 'c':
        case 'C':
             if(stay_Hour <= 3)
                 fir_Park_Fee = stay_Hour * 0;
             else 
             {
                 fir_Park_Fee = 3 * 0;  
                 sec_Park_Fee = (stay_Hour - 3) * 1.5;
             }
             break;
        case 't':
        case 'T':
             if(stay_Hour <= 2)
                 fir_Park_Fee = stay_Hour * 1;
             else 
             {
                 fir_Park_Fee = 2 * 1;
                 sec_Park_Fee = (stay_Hour - 2) * 2.3;
             }
             break;
        case 'b':
        case 'B':
             if(stay_Hour <= 1)
                 fir_Park_Fee = stay_Hour * 2;
             else 
             {
                 fir_Park_Fee = 1 * 2;
                 sec_Park_Fee = (stay_Hour - 1) * 3.7;
             }             
             break;
        default:
             printf("Input of the types of vehicles is error \n"); 
             break;  
    }
    
    tol_Park_Fee = fir_Park_Fee + sec_Park_Fee;
    
    return tol_Park_Fee;
}
