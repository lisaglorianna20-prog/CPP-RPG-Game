/*
* c program model a simple calculator
* by assistant
*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void clearBuffer(); // 重點中的重點，清除緩衝區
int addition(int a, int b){return a + b;};
int subtraction(int a, int b){return a - b;};
int multiplication(int a, int b){return a * b;};
double division(int a, int b){return (double)a / b;};
int power(double a, int b){return pow(a, b);};

int main(void)
{
	int ch = 0, num1, num2, intResult, isNum;	
	double douResult;

	printf("1.    Addition\n");
	printf("2.    Subtraction\n");
	printf("3.    Multiplication\n");
	printf("4.    Division\n");
	printf("5.    Power(up to power 4)\n");
	printf("6.    Quit\n");
		
    while(ch != 6)
    {                                 
        printf("Enter the choice ==> "); 
        isNum = scanf("%d", &ch);
        
	    clearBuffer(); 
    	
    	if(ch == 6) return 0;
    	
    	printf("Enter two number ==> ");
    
    	isNum = scanf("%d%d", &num1, &num2);
    
    	/* 判斷是否為數字 */
    	while(isNum != 2)
    	{
            clearBuffer();   
                
    		printf("輸入錯誤,請重新輸入兩數字: ");		
    		isNum = scanf("%d%d", &num1, &num2);
    	}
    
    	switch(ch)
    	{
    		case 1:
    			intResult = addition(num1, num2);
    
    			printf("Result ==> %d\n", intResult);
    			break;
    		case 2:
    			intResult = subtraction(num1, num2);
    
    			printf("Result ==> %d\n", intResult);
    			break;
    		case 3:
    			intResult = multiplication(num1, num2);
    
    			printf("Result ==> %d\n", intResult);
    			break;
    		case 4:
    			if(num2 == 0) // 判斷分母有無為0狀況 
    				printf("分母不能為0\n"); 
    			else
    			{
    				douResult = division(num1, num2);
    				
    				printf("Result ==> %.2lf\n", douResult);
    			}
    			break;
    		case 5:
                if(num2 > 4) // 判斷是否有無大於4
                    printf("錯誤，請不要輸入次方大於4\n");
                else
                {
        			intResult = (int)power((double)num1, num2);
        			
        			printf("Result ==> %d\n", intResult);
                }
    			break;
    		default:		    
    			printf("選擇錯誤\n");
    			break;
    	}
    	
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

