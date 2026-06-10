#include <stdio.h>
#include <cstdlib>

/* Program for determining a student's grade */

void Read_Score();
void Determine_Grade(int, int, int);
void Print(double, double, int);

int main()
{
    Read_Score();
    
    system("pause");   
    return 0;
}

void Read_Score()
{
    int fir_Score, sec_Score, thi_Score; 
    
    printf("Please enter first to third score(between 0 and 100) \n");
    scanf("%d %d %d", &fir_Score, &sec_Score, &thi_Score);
    
    Determine_Grade(fir_Score, sec_Score, thi_Score);
}

void Determine_Grade(int fs, int ss, int ts)
{
    double tol_Avg_Score = (double)(fs + ss + ts) / 3;
    double sec_Thi_Avg_Score = (double)(ss + ts) / 2;
    
    Print(tol_Avg_Score, sec_Thi_Avg_Score, ts);  
}

void Print(double tas, double stas, int t)
{
    if(tas >= 90)
        printf("The grade is A \n");
    else if(tas >= 70 && tas < 90)
        if(t > 90)
            printf("The grade is A \n");
        else
            printf("The grade is B \n");
    else if(tas >= 50 && tas < 70)
        if(stas > 70)
            printf("The grade is C \n");
        else
            printf("The grade is D \n");
    else if(tas < 50)
        printf("The grade is F \n");
}
