/*
* 亂數產生資料並輸入檔案為num.bin，再將這些資料重新排列再一次輸出成num_sorted.bin
*/
#include <stdio.h>
#include <stdlib.h>

void place_largest(int array[], int n);
void select_sort(int array[], int n);

int main()
{
	FILE *numFile, *num_sortedFile;
	int i = 0, num[300], n;

    if(!(numFile = fopen("num.bin", "wb"))) // wb寫入二進檔 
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
	
	fclose(numFile); // 關閉檔案串流 
	
    if(!(numFile = fopen("num.bin", "rb"))) // rb讀入二進檔  
	{
		printf("不能打開檔案!\n");
		return 0;
	}
	
    fread(num, sizeof(int), 300, numFile);	
    
   	i = 0;
	while(i < 300)
    {
		printf("%d\t", num[i]);		
		i++;
		if(i % 10 == 0) printf("\n");
	}
	
    if(!(num_sortedFile = fopen("num_sorted.bin", "wb"))) // wb寫入二進檔  
	{
		printf("不能寫入檔案!\n");
		return 0;
	} 	
	
	select_sort(num, 300);
	
    fwrite(num, sizeof(int), 300, num_sortedFile);
	
	fclose(numFile); // 關閉檔案串流
    fclose(num_sortedFile); // 關閉檔案串流
    
	system("pause");
	return 0;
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
