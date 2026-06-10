/*
 * Program for using recursive function to countig char    Data:2015/1/12
 */
 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 100

int count(char ch, const char *str);

int main()
{
	FILE *read;
	char ch = 'i', str[SIZE];                       /* ch = want to find char                                 */
	int j = 0;
	
	/* open file  */
	read  = fopen("input.txt", "r");
	if(read == NULL)
	{
		printf("File is not exist!");
	}

	fgets(str, SIZE, read);                       /* str[SIZE] = store string from file                      */
	
	/* print string */
	while(str[j] != '\0')
	{
		printf("%c", str[j]);
		j++;
	}

	printf("\nChar '%c' has appeared '%d' in the file message. ", ch, count(ch, str));
	
	/* close file */	
	fclose(read);
	system("pause");
	return 0;
}

/* find char and count */
int count(char ch, const char *str)
{
	int CountChar;
    
	if(str[0] == '\0')                            /* while array is null                                     */
	{
		CountChar = 0;	
	}
	else if(str[0] == ch)                         /* while array[0] = 'i'                                    */
	{
		CountChar = 1 + count(ch, &str[1]);       /* CountChar = (array[0] = 'i') + count(char ch, array[1]) */
	}
	else                                          /* array[0] != 'i'                                         */
	{
		CountChar = count(ch, &str[1]);             
	}
	
	return CountChar;
}
