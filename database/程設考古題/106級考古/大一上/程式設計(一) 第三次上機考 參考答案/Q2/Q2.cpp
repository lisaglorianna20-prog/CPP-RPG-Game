/*
* 璸衡眖2009-2012珇礟(TOYOTABMWLEXUS)┮芥ó进戈 
*/
#include <stdio.h>
#include <stdlib.h>

int maxNumIndex(int *bandSum, int size); // 俱计皚い程计index 

int main(void)
{
    int car[3][4] = {{210, 326, 250, 264}, {196, 214, 258, 396}, {184, 276, 320, 316}};   
    int bandSum[3] = {0, 0, 0}; 
    int yearSum[4] = {0, 0, 0, 0};
    char band[3][7] = {{"TOYOTA"}, {"BMW"}, {"LEXUS"}};
    char year[4][5] = {{"2012"}, {"2011"}, {"2010"}, {"2009"}};
    int i, j, index, maxNum, recordI, recordJ;
    
    /* For A */
    for(i = 0; i < 3; i++)
        for(j = 0; j < 4; j++)
            bandSum[i] = bandSum[i] + car[i][j]; // 璸衡2009-2012–珇礟羆芥ó进
        
    index = maxNumIndex(bandSum, 3);
    
    printf("A.\n");
    printf("The Model of sale champion is %s and its sale number is %d\n\n", band[index], bandSum[index]);
    
    /* For B*/ 
    for(i = 0; i < 4; i++)
        for(j = 0; j < 3; j++)
            yearSum[i] = yearSum[i] + car[j][i]; // 璸衡2009-2012羆芥ó进
    
    printf("B.\n");
    
    for(i = 0; i < 4; i++)
        printf("The number of car sale in %s is %d\n", year[i], yearSum[i]);
        
    index = maxNumIndex(yearSum, 4);
    
    printf("The highest number of car sale is %d and it year is %s\n\n", yearSum[index], year[index]);
    
    /* For C */
    maxNum = car[0][0];
    recordI = 0;
    recordJ = 0;
    
    /* 俱计皚い程计index */
    for(i = 0; i < 3; i++)
        for(j = 0; j < 4; j++)
        if(car[i][j] > maxNum)
        {
            maxNum = car[i][j];
            recordI = i;
            recordJ = j;
        }    
        
    printf("C.\n");    
    printf("The highest number of car sale is in %s and brand is %s and sale number is %d\n", year[recordJ], band[recordI], car[recordI][recordJ]);
    
    system("pause");
    return 0;
}

int maxNumIndex(int *bandSum, int size)
{
    int maxNum, record, i;
    
    maxNum = bandSum[0];
    record = 0;
    
    for(i = 0; i < size; i++)
        if(bandSum[i] > maxNum)
        {
            maxNum = bandSum[i];
            record = i;
        }
        
    return record;
}
