/*
* 計算從1+2+3......+n的總和(遞迴版本) 
*/
#include <stdio.h>
#include <stdlib.h>

int sumN(int n);
void clearBuffer(); // 清除緩衝區 

int main(void)
{
    int n = 0, ans;
    
   	/* 判斷是否輸入為大於1的整數 */
	do
	{          
		printf("Please input the number of n: ");
		scanf(" %d", &n);
		clearBuffer();
	}while(n < 1);
    
    ans = sumN(n);
    
    printf("The answer is: %d\n", ans);
    
    system("pause");
    return 0;
}

int sumN(int n)
{
    if(n == 1)
        return 1;
    return n + sumN(n-1);
}

void clearBuffer()
{
	char c = ' ';
	
	/* 不斷的去讀取緩衝區的內容，直到讀到'\n'即為結束 */
	while(c != '\n') 
		scanf("%c", &c);
}
