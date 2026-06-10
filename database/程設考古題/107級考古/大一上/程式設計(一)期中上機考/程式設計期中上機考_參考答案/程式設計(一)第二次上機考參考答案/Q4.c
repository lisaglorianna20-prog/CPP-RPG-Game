/*
 * Program for calculating batting average       Date:2014/11/10
 */
 
#include <stdio.h>
#include <stdlib.h>

double Comp_avgBat(int, int);                                                   /* calculate batting average                                */

int main()
{
    FILE *inp, *outp;                                                           /* pointer to input/output file                             */

    int  isPnum, isRecord;                                                     /* validate value for player number/record                  */

    char item = ' ';                                                            /* file's item                                              */
    int  Pnum;
	int  hits, atBat;

    /* open file */
    inp  = fopen("BATTING.IN", "r");
    outp = fopen("BATTING.OUT", "w");
    
    /* file isn't exist or builded */
    if(inp == NULL || outp == NULL)
    {
           printf("File is error.\n");       
    }
    
    /* read player's number in file */
    isPnum = fscanf(inp, "%d", &Pnum);                                          /* validate value returned by player number of "BATTING.IN" */
    while(isPnum != EOF)                                                        /* when read a number                                       */   
    {
           fprintf(outp, "\nThe player is %d\nThe batting record : ", Pnum);    /* write into "BATTING.OUT"                                 */
           hits = 0;
	       atBat = 0;
           
           /* read record in file */
           isRecord = fscanf(inp, " %c", &item);                                /* validate value returned by record of "BATTING.IN"        */
           while(isRecord != EOF && item != '\n')                               /* determine read char                                      */
		   {
                 fprintf(outp, "%c", item);                                     /* write into "BATTING.OUT"                                 */
                 
                 /* determine item's char */
                 switch(item)
                 {
                             case 'H':
                                  hits++;
                                  atBat++;
                                  break;
           
                             case 'O':
                                  atBat++;
                                  break;
                             
                             default:
								  if(item != 'W' && item != 'S' && item != 'P')
                                          printf("The content of file is error.\n");
                 } 
                                     
                 isRecord = fscanf(inp, "%c", &item);                
           }

           fprintf(outp, "\nThe hit batting average : %.4f\n", Comp_avgBat(hits, atBat));                           
           isPnum = fscanf(inp, "%d", &Pnum);                                   /* scan file again                                           */
    }
    
    /* colse file */     
    fclose(inp);
    fclose(outp);
    
    system("pause");
    return 0;
}

/* calculate batting average */
double Comp_avgBat(int hits, int atBat)
{
     double avgBat;     
     
	 avgBat = (double)hits / atBat;

     return avgBat;               
}
