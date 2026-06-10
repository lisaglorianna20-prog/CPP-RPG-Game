/* 
* 計算各候選人分區的投票數，並show各個結果出來 
*/ 
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int vote[5][4] = {{192,49,206,37},{147,90,312,21},{186,12,121,38},{114,21,408,39},{267,13,382,29}};
    char candidate[4] = {'A', 'B', 'C', 'D'};
    int precinctVote[5] = {0, 0, 0, 0, 0}; // 分區的總投票數 
    int CandidateVote[4] = {0, 0, 0, 0}; // 候選人的總投票數 
    int i, j, voteSum = 0;
    
    /* For A */ 
    for(i = 0; i < 5; i++)
        for(j = 0; j < 4; j++)
            precinctVote[i] += vote[i][j];
                          
    printf("A.\n");
    printf("選區\t候選人\t候選人\t候選人\t候選人\n");
    printf("    \t  A\t  B\t  C\t  D\n");
    
    for(i = 0; i < 5; i++)
    {
        printf("%d\t", i + 1);
        for(j = 0; j < 4; j++)
        {
            printf("  %d%%\t", 100 * vote[i][j] / precinctVote[i]);          
        }
        printf("總投票數 %d", precinctVote[i]);
        printf("\n");
    }
    
    printf("\n");
    
    /* For B */      
    for(i = 0; i < 4; i++)
    {
        for(j = 0; j < 5; j++)
            CandidateVote[i] += vote[j][i];
        voteSum += CandidateVote[i];
    }

    printf("B.\n");
    printf("\t候選人\t候選人\t候選人\t候選人\n");
    printf("\t  A\t  B\t  C\t  D\n");
    
    printf("投票數\t");        
    for(i = 0; i < 4; i++)
        printf("  %d\t", CandidateVote[i]); 
    
    printf("\n百分比\t");   
    for(i = 0; i < 4; i++)
        printf("  %d%%\t", 100 * CandidateVote[i] / voteSum);  
    
    printf("\n\n");
               
    /* For C */  
    printf("C.\n");
    
    int firstVote = CandidateVote[0], 
        secondVote = CandidateVote[1], first, second, temp;
    
    /* 整數矩陣內取出兩個最大的數值*/
    i = 0;
	while( i < 4){
		if(CandidateVote[i] > firstVote)
		{
		    temp = firstVote;
			firstVote = CandidateVote[i];
			first = i;
			if(firstVote >= secondVote)
			    secondVote = temp;
            
        }
		else if(CandidateVote[i] > secondVote)
		{
			secondVote = CandidateVote[i];
			second = i;
        }		
		i++;
	}
       
    if((double)firstVote / voteSum >= 0.5)
        printf("The winner is candidate %c\n", candidate[first]);
    else
        printf("Both candidate %c and candidate %c enter a runoff.\n", candidate[first], candidate[second]);
        
    system("pause");
    return 0;
}
