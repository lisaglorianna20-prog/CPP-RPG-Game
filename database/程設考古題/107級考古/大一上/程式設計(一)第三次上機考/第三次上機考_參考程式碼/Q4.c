/*
 * Program for storing lists of names and ages          Data:2014/12/15
 */
 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_NUM 8

int alpha_first(char *list[], int min_sub, int max_sub);
void select_sort(char *list[], char *age_list[], int n);
void swap(char *[], int, int);

int main()
{
	char name[NAME_NUM][15] = {"Lin,Mike",
	                           "Lynn,Jeremy",
	                           "Hsu,Julia",
	                           "Ryan,Lios",
	                           "Lee,Angela",
	                           "DuMond,Kristin",
	                           "Chen,Pedro",
	                           "Shawn,Carrol"};
	
	char age[NAME_NUM][3]   = {"48",
	                           "25",
	                           "46",
	                           "27",
	                           "30",
	                           "18",
	                           "35",
	                           "58"};
	char *nameP[NAME_NUM], 
         *ageP[NAME_NUM];                                                    /* use for array to sort      */                                                     

	int i;
	printf("Original List\n-------------------------\n");
	
	/* fills array of pointers and sort */
	for(i = 0; i < NAME_NUM; i++)
	{
		nameP[i] = name[i];                                                    /* copies only address       */
		ageP[i]  = age[i];

		printf("%s\t%s\n", nameP[i], ageP[i]);
	}

    printf("\n\nAlphabetized List\n-------------------------\n");	
	
	select_sort(nameP, ageP, NAME_NUM);
	
	for(i = 0; i < NAME_NUM; i++)
	{
		printf("%s\t%s\n", nameP[i], ageP[i]);
	}

    system("pause");
    return 0;
}

/* selection sorting function */
void select_sort(char *list[], char *age_list[], int n)
{
	int fstIndex,                                                               /* first element's index      */
		minIndex;                                                               /* minimum index of subarray  */

	for(fstIndex = 0; fstIndex < n - 1; fstIndex++)
	{
		minIndex = alpha_first(list, fstIndex, n - 1);

		if( fstIndex != minIndex)
		{
            /* swap */
            swap(list, fstIndex, minIndex);
            swap(age_list, fstIndex, minIndex);
		}
	}
}


/* find index of alpha */
int alpha_first(char *list[], int min_sub, int max_sub)
{
	int i;                                   

	for(i = min_sub + 1; i <= max_sub; ++i)
	{
		if(strcmp(list[i], list[min_sub]) < 0)
		{
			min_sub = i;
		}
	}
	return min_sub;
}

/* swap the element*/
void swap(char *list[], int fstIndex, int minIndex)
{
     char *temp;
     temp = list[fstIndex];
     list[fstIndex] = list[minIndex];
     list[minIndex] = temp;
 }
