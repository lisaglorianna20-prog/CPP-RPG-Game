/*
* c program calculate and output file for baseball player's batting average 
* by assistant
*/
#include <stdio.h>
#include <stdlib.h>

/* 計算平均打擊 */
double calBatAvg(int hitNum,int at_bat){return (double)hitNum / at_bat;};

int main(void)
{
	FILE *inp, *outp;
	int playerNum; // playerNum打者的號碼 	
	char record, inpStatus; // 紀錄打者的紀錄 
	double batAvgScore;

	/* 判斷是否能打開檔案 */
	if(!(inp = fopen("BATTING.IN.txt", "r")))
	{
		printf("不能打開檔案!\n");
		return;
	} 
	
	/* 判斷是否能寫入檔案 */
	if(!(outp = fopen("BATTING.OUT.txt", "w")))
	{
		printf("不能寫入檔案!\n");
		return;
	}

	inpStatus = fscanf(inp, "%d", &playerNum);

	while(inpStatus != EOF) // 判斷是否是EOF(檔案的結尾) 
	{
        int at_bat = 0, hitNum = 0;
        
		fprintf(outp, "Player %d's record: ", playerNum);	
		fscanf(inp, " %c", &record); // %c之前留一個空格是避免讀到一個空格
		
		/* 去讀每個字元，並且寫入到檔案，直到遇到換行符號 */
		do {
				/* 偵測字元的型態 */            
				if(record == 'H')
				{
					hitNum++;
					at_bat++;
				} 
				else if(record == 'O')
					at_bat++;
                else if(record != 'W' && record != 'S' && record != 'P')
                    printf("檔案內容部分錯誤，請重新檢查");	
					
                fprintf(outp, "%c", record);
                fscanf(inp, "%c", &record);                 						    			    	
		    }while (record != '\n');	

		batAvgScore = calBatAvg(hitNum, at_bat);		
		
		fprintf(outp, "\nPlayer %d's batting average:%.2f\n", playerNum, batAvgScore);
		fprintf(outp, "\n");
		inpStatus = fscanf(inp , "%d", &playerNum);
	}

	fclose(inp); // 釋放記憶體空間動作
	fclose(outp); // 釋放記憶體空間動作
	
	system("pause");
	return 0;
}

