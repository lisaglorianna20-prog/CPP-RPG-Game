/*
* c program calculate and display employees information 
* by assistant
*/
#include <stdio.h>
#include <stdlib.h>

void Comp_Salary(int, int, char, double*, double*); // 判斷稅率與計算稅金
void clearBuffer(); // 重點中的重點，清除緩衝區 

int main(void)
{
	int empNumber, isNum, i, workHour, hourPay;
	double netSalary, paidTax;
	char name, gender;

	printf("請輸入員工人數(至少大於等於0): ");
	isNum = scanf("%d", &empNumber);
	
	/* 判斷輸入為整數 */
	while(isNum == 0)
	{
        clearBuffer(); 
          
		printf("輸入錯誤,請重新輸入人數: ");
		isNum = scanf("%d", &empNumber);
	}

	for(i = 0; i < empNumber; i++)
	{        
		workHour = 0;  
        hourPay = 0;
		
        clearBuffer(); // 避免緩衝區有多餘的資訊，而導致錯誤
        
        printf("請輸入員工的姓名(只讀一個字元): ");
		scanf(" %c", &name);
		
		clearBuffer();
		
		printf("請輸入員工的性別(m or f): "); 		
		scanf(" %c", &gender);
		
		/* 判斷輸入為m或f */
        while(gender != 'm' && gender != 'f')
        { 
            clearBuffer();  
                   
    		printf("性別錯誤，請重新輸入: ");
			scanf(" %c", &gender); 
        }
		
		printf("請輸入員工的工作時數: "); 
		scanf(" %d", &workHour);
		
		/* 判斷輸入是否介於0 < workHour <= 80*/
		while(workHour <= 0 || workHour > 80)
        { 
            clearBuffer();
            
    		printf("工作時數錯誤，請重新輸入: ");
    		scanf(" %d", &workHour); 
		}
		
		printf("請輸入員工的工作時薪: "); 
		scanf(" %d", &hourPay);
      
        /* 判斷輸入是否hourPay > 0 */	  
		while(hourPay <= 0)
        { 
            clearBuffer();
            
    		printf("工作時薪錯誤，請重新輸入: ");
    		scanf(" %d", &hourPay); 
		}
		
		printf("第%d名員工:\n", i + 1);
        printf("姓名為: %c\n", name);

        Comp_Salary(workHour, hourPay, gender, &netSalary, &paidTax);
        
        printf("稅金: %.0lf\n", paidTax); 
        printf("淨賺: %.0lf\n", netSalary);       
	}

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

void Comp_Salary(int workHour, int hourPay, char gender, double *netSalary, double *paidTax)
{	
    int salary = 0;
    
    if(40 < workHour && workHour < 60)
	{
		salary =  2 * workHour * hourPay;
		printf("薪水為: %d\n", salary);
	}
	else if(workHour >= 60)
	{
		salary =  3 * workHour * hourPay;
		printf("薪水為: %d\n", salary);
	}
	else
	{
		salary = workHour * hourPay;
		printf("薪水為: %d\n", salary);
	}

	switch(gender)
	{
        case 'M':
		case 'm':
		    printf("獎金: %d\n", 100);
			printf("稅率: %d%%\n", 8);
            			
			*netSalary = salary * (1 - 0.08) + 100;
            *paidTax = salary * 0.08;			
			break;
		case 'F':
		case 'f':
            printf("獎金: %d\n", 200);
			printf("稅率: %d%%\n", 6);
			
			*netSalary = (double)salary * (1 - 0.06) + 200;			
			*paidTax = salary * 0.06;
			break;
		default:
			break;
	}
}
