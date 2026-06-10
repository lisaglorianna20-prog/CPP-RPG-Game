/*
 * Program for calculating sales          Date:2014/12/15              
 */

#include <stdio.h>
#include <stdlib.h>

#define MODLE 3
#define YEAR 4

int main()
{
	int car[MODLE][YEAR] = {{210, 326, 250, 264},
                            {196, 214, 258, 396}, 
	                        {184, 276, 320, 316}};        /* define array of car's sale for each year                 */
 
	int Year[YEAR]       = {2013, 2012, 2010, 2009};      /* define array of year                                     */
	
	char Brand[MODLE][7] = {"TOYOTA", "BMW", "LEXUS"};    /* define array of brand. [7]=[6+1]=char+'\0'               */

	int maxNumA = 0,
        maxNumB = 0, 
        maxNumC = 0;                                      /* use for find each question's maximum                     */
        
	int indexI = 0,                                    
        indexJ = 0;                                       /* row's index i & column's index j                         */
        
	int i,j;                                              /* use for loop                                             */
    
	/* A */
	printf("A.\n");
	int totalNum[MODLE] = {0};
	
	for(i = 0; i < MODLE; i++)                             /* run row ("TOYOTA", "BMW", "LEXUS")        ¡÷             */
	{
		for(j = 0; j < YEAR; j++)                          /* run column (2013, 2012, 2010, 2009)      ¡õ¡@            */
		{
			totalNum[i] = totalNum[i] + car[i][j];	       /* store total number of car sold for each brand into array */     	
		}

    	printf("%s\t %d\n", Brand[i], totalNum[i]);
    	
		/* find the maximum */
		if(totalNum[i] > maxNumA)
		{
			maxNumA = totalNum[i];
			indexI = i;                                    /* index of the total number(maximum) for seaching brand    */
		}
	}
	printf("The Model of sale champion : %s\nIts sales number : %d\n", Brand[indexI], maxNumA);

	/* B */
	printf("\nB.\n");
	int saleNum[YEAR] = {0};
	
	for(i = 0; i < YEAR; i++)                              /* run column (2013, 2012, 2010, 2009)        ¡õ            */
	{
        printf("%d\t", Year[i]);

		for(j = 0; j < MODLE; j++)                         /* run row ("TOYOTA", "BMW", "LEXUS")         ¡÷            */
		{
			saleNum[i] = saleNum[i] + car[j][i];
		}

		if(saleNum[i] > maxNumB)
		{
			maxNumB = saleNum[i];
			indexI = i;
		}  
	}

	printf("\n");
	for(i = 0; i < YEAR; i++)
	{
		printf("%d\t", saleNum[i]);
	}
	printf("\nThe hightest annual number of car sale : %d\nIts year : %d\n", maxNumB, Year[indexI]);

	/* C */
	printf("\nC.\n");
	for(i = 0; i < MODLE; i++)
	{
		for(j = 0; j < YEAR; j++)
		{
			if(car[i][j] > maxNumC)
			{
				maxNumC = car[i][j];
				indexI = i;
				indexJ = j;
			}
		}
	}
	printf("The the hightest number of car sale info with 2009-2013 :\n%d, %s, %d\n", Year[indexJ], Brand[indexI], maxNumC);

	system("pause");
	return 0;
}
