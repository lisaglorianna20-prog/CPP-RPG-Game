/*
 * Program for selection sorting function to sort random 500 integers        Date:2014/12/15
 */
 
#include <stdio.h>
#include <stdlib.h>

#define MIN 9
#define MAX 999
#define NUMBER 500

void select_sort(int list[], int n);
int get_min(int list[], int FstIndex, int LastIndex);

int main()
{
	FILE *Num;
	
	int intRandom[NUMBER],
	    i, 
		item;

	/* create file "num.dat" and write  */
	if(!(Num = fopen("num.dat", "w")))
	{
		printf("File can't write!\n");
		return 0;
	}
	
    for(i = 0; i < NUMBER; i++)
	{
		 fprintf(Num, "%d\n", rand()%(MAX + 1 - MIN) + MIN);  /* Hint:rand()%11 can randomly generate a number between 0~10 
												               * ex:11%11=0, 12%11=1, 13%11=2, ..., 20%11=9, 21%11=10, 22%11=0
												               * rand()%(999 +1)    can randomly generate a number between 0~999
												               * rand()%(1000-9)    can randomly generate a number between 0~990 
												               * rand()%(1000-9) +9 can randomly generate a number between (0+9)~(990+9)
														       */
	}
	fclose(Num);

	/* read file and store into array */
	if(!(Num = fopen("num.dat", "r")))
	{
		printf("File is error!\n");
		return 0;
	}
	
	for(i = 0; i < NUMBER; i++)
	{
		fscanf(Num, "%d\n", &item);
		intRandom[i] = item;
	}
	fclose(Num);

	/* show original array */
	printf("The original array:\n");
	for(i = 0; i < NUMBER; i++)
	{
		printf("%d\t", intRandom[i]);
	}

	/* show sorted array */
	printf("\n\nThe sorted array:\n");
	select_sort(intRandom, NUMBER);
	for(i = 0; i < NUMBER; i++)
	{
		printf("%d\t", intRandom[i]);
	}

    system("Pause");
    return 0;
}

/* selection sorting function */
void select_sort(int list[], int n)
{
	int fstIndex,                                      /* first element's index       */
		temp,                                          /* temporary storage           */
		minIndex;                                      

	for(fstIndex = 0; fstIndex < n - 1; ++fstIndex)        /*******************************/
	{
		minIndex = get_min(list, fstIndex, n - 1);         /* index of subarray's minimum */
		
		/* swap */
		if(fstIndex != minIndex)
		{
			temp = list[fstIndex];
			list[fstIndex] = list[minIndex];
			list[minIndex] = temp;
		}
	}
}

/* find index of subarray's minimum */
int get_min(int list[], int FstIndex, int LastIndex)
{
	int i;                                   

	for(i = FstIndex + 1; i <= LastIndex; i++)
	{
		if(list[i] < list[FstIndex])
		{
			FstIndex = i;
		}
	}	
	return FstIndex;
}
