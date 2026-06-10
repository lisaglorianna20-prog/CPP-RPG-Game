/*
* 亂數產生資料並輸入檔案為num.txt，再將這些資料重新排列再一次輸出成num_sorted.txt 
*/
#include <stdio.h>
#include <stdlib.h>

void place_largest(int array[], int n);
void select_sort(int array[], int n);

int main()
{
	FILE *numFile, *num_sortedFile;
	int i = 0, num[300], numSort[300];

    if(!(numFile = fopen("num.txt", "w")))
	{
		printf("不能寫入檔案!\n");
		return 0;
	}  
	
	while(i < 300)
    {
		fprintf(numFile, "%d\n", rand() % 991 + 9); // 產生 9-999隨機的數值(這次個技巧要學起來) 
		i++;
	}
	
	fclose(numFile); // 關閉檔案串流 
	
    if(!(numFile = fopen("num.txt", "r")))
	{
		printf("不能打開檔案!\n");
		return 0;
	}
	
	i = 0;	
    	
	while(i < 300)
    {
		fscanf(numFile, " %d", &num[i]);
		numSort[i] = num[i];
		i++;
	}	
	
    if(!(num_sortedFile = fopen("num_sorted.txt", "w")))
	{
		printf("不能寫入檔案!\n");
		return 0;
	} 
	
	fprintf(num_sortedFile, "original array:\n");
	
	i = 0;	
	
	while(i < 300)
    {
		fprintf(num_sortedFile, "%d ", num[i]);
		i++;
	} 
	
	select_sort(numSort, 300);
	
	fprintf(num_sortedFile, "\n\nsorted array:\n");
	
	i = 0;
	
	while(i < 300)
    {
		fprintf(num_sortedFile, "%d ", numSort[i]);
		i++;
	}
	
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
