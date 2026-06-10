/*
* c program print a one-month calendar
* by assistant
*/
#include <stdio.h>
#include <stdlib.h>

void printCalendar(int, int); // 列印一個月的日曆
void clearBuffer(); // 重點中的重點，清除緩衝區

int main(void)
{
    int month, starting_day, isNum;
    
    printf("Enter number of days in month: ");
    isNum = scanf("%d", &month);
    
	/* 判斷是否為數值 */
	while(isNum == 0)
	{
        clearBuffer();
                
		printf("輸入錯誤,請重新輸入天數: ");
		isNum = scanf("%d", &month);
	}    
	
    printf("Enter starting day of the week(1=Sun., 7=Sat.): ");
    isNum = scanf("%d", &starting_day);
    
	/* 判斷是否為數值 */
   	while(isNum == 0)
	{
        clearBuffer();    
          
		printf("輸入錯誤,請重新輸入起始星期: ");		
		isNum = scanf("%d", &starting_day);
	}
    
    printCalendar(month, starting_day);
    
    system("pause");
    return 0;
}

void clearBuffer()
{
	char c = ' ';
	
	/* 不斷的去讀取緩衝區的內容，直到讀到'\n'即為結束 */
	while(c != '\n') 
		scanf("%c", &c);
}

void printCalendar(int month, int starting_day)
{
    int i,c=1, p=1; // c去控制空白數, p為輸出的日期數字
    
    while(p <= month)
    {
        for(i = 0; i < 7; i++) // run 7 times 換行 
            /* 控制空白數 */
            if(c < starting_day)
            {
                printf("\t");
                c+=1;
            }
            else
            {
                if(p > month) // 超過輸入的天數即退出 
                     break;
                else
                {
                    /* 加入對齊和輸出日期 */
                    if(p < 10)               
                        printf(" %d\t", p);  
                    else                    
                        printf("%d\t", p);                       
                    p+=1;
                }
            }
            
        printf("\n");
    }
}
