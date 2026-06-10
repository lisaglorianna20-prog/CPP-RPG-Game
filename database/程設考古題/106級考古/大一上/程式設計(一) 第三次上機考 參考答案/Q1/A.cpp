/*
* 計數字串中的含有指定字元數目(遞迴版本)
*/
#include <stdio.h>
#include <stdlib.h>

int count(char ch, const char *str); // 在參數裡多加個const修飾詞，避免函數操作矩陣時，更動到裡面的值
void clearBuffer();

int main(void)
{
    char str[80];
    char target, detChar;
    int my_count;
    
    printf("Enter up to 79 characters.\n");
    gets(str);
    
    printf("Enter the character you want to count: ");
    scanf("%c", &target);
    
    /* 判斷輸入是否為字元(可能輸入是字串必須排除) */
    do
    {
        scanf("%c", &detChar);
        if(detChar == '\n')
            break;
        else
            printf("Input error, please enter the character you want to count again: ");
            clearBuffer();
    }while(scanf("%c", &target));
    
    my_count = count(target, str);
    printf("The number of occurrences of %c in \n\"%s\" is %d\n", target, str, my_count);
    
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

int count(char ch, const char *str)
{
    int ans;
    
    if(str[0] == '\0')
        ans = 0;
    else
        if(ch == str[0])
            ans = 1 + count(ch, &str[1]);
        else
            ans = count(ch, &str[1]);
            
    return ans;
}
