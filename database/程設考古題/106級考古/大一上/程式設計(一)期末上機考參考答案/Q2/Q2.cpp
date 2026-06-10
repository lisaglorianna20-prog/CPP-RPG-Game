/*
* 搜索整數陣列指定的數值並輸出其index 
*/
#include <stdio.h>
#include <stdlib.h>
 
int search(const int num[], int detNumber, int size); // 在參數裡多加個const修飾詞，避免函數操作矩陣時，更動到裡面的值 
void clearBuffer(); // 清除緩衝區 
void place_largest(int array[], int n);
void select_sort(int array[], int n);

int main()
{
	FILE *numFile;
	int i = 0, num[300], inpNumber, index, n;

    if(!(numFile = fopen("num.bin", "wb")))
	{
		printf("不能寫入檔案!\n");
		return 0;
	} 
	
	while(i < 300)
    {
        n = rand() % 991 + 9;// 產生 9-999隨機的數值
        fwrite(&n, sizeof(int), 1, numFile);
		i++;
	}
	
	fclose(numFile);
    
    if(!(numFile = fopen("num.bin", "rb")))
	{
		printf("不能打開檔案!\n");
		return 0;
	} 	
	
    fread(num, sizeof(int), 300, numFile);	
    
    select_sort(num, 300);	
	
	/* 判斷輸入是否介於9到999之間 */			
	do{         
		printf("Please input the number: ");
		scanf(" %d", &inpNumber);
		clearBuffer();
    }while (!(inpNumber >= 9 && inpNumber <= 999));
     
    index = search(num, inpNumber, 300);
    
    if(index != -1)
        printf("The search number is %d and its index is: %d\n", inpNumber, index);
    else
        printf("The number not found message.\n");     
    
   	fclose(numFile); // 關閉檔案串流 

	system("pause");
	return 0;
}

int search(const int num[], int detNumber, int size)
{
     int i, index = -1;     
     
     for(i = 0; i < size; i++)
     {
           if(num[i] == detNumber)
           {           
               index = i; 
               break;              
           }
     }
     
     return index;  
}

void clearBuffer()
{
	char c = ' ';
	
	/* 不斷的去讀取緩衝區的內容，直到讀到'\n'即為結束 */
	while(c != '\n') 
		scanf("%c", &c);
}

void place_largest(int array[], int n)
{
    int temp, j, max_index;
    
    max_index = n - 1;
    for(j = n - 2; j >= 0; --j)
        if(array[j] > array[max_index])
            max_index = j;
            
    if(max_index != n - 1)
    {
        temp = array[n - 1];
        array[n - 1] = array[max_index];
        array[max_index] = temp;
    }
}

void select_sort(int array[], int n)
{
    if(n > 1)
    {
        place_largest(array, n);
        select_sort(array, n - 1);
    }
}


