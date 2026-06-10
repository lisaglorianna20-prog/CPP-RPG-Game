/*
 * Program for using recursive function to finding feasible path              Data:2015/1/12
 * P.S 使用遞迴找出路線後, 複製陣列處理座標輸出 
 */

#include <stdio.h>
#include <stdlib.h> 
#define SIZE 8
#define startI 0                                                          /* 起點 x 座標                                                          */
#define startJ 0                                                          /* 起點 y 座標                                                          */

void findPath(char[SIZE][SIZE], int, int, int *, int);                    /* findPath(陣列, 座標 x, 座標 y, 路徑數, 判斷執行"find路徑/print路徑") */

int main(void) 
{ 
    int i, j,                                                             /* for使用                                                              */
	       path = 0,                                                      /* 存放路徑數                                                           */ 
           func = 1;                                                      /* 判斷功能 1: 找路徑 2:輸出路徑                                        */ 
  	
    /* 迷宮陣列 */ 
    char c_maze[SIZE][SIZE] =  {{' ', ' ', ' ', 'X', ' ', ' ', ' ', 'X'},
                                {' ', 'X', ' ', ' ', ' ', 'X', ' ', ' '},
                          		{' ', ' ', 'X', 'X', 'X', ' ', 'X', ' '}, 
                          		{'X', ' ', 'X', ' ', 'X', ' ', 'X', ' '},                         
                          		{' ', ' ', 'X', 'X', 'X', ' ', 'X', ' '},
                         		{' ', 'X', ' ', ' ', ' ', 'X', 'X', ' '},
                          		{' ', 'X', ' ', 'X', ' ', 'X', 'X', ' '},
                          		{' ', ' ', ' ', 'X', ' ', ' ', ' ', ' '}};

    /* 顯示迷宮 */                      
    printf("Show maze: □ - 表示可行的路 / Ｘ - 表示牆壁 \n\n"); 
    for(i = 0; i < SIZE; i++) 
    { 
        for(j = 0; j < SIZE; j++)
        { 
            if(c_maze[i][j] == 'X')
            { 
                printf("Ｘ");     
            } 
            else
            { 
                printf("□");
            }
        } 
        printf("\n"); 
    }
    printf("\n----------------------------------------\n\n"); 

    findPath(c_maze, startI, startJ, &path, func);                               /* 執行func = 1 : 找路徑                                                  */ 
	
    if(path == 0)
    {
        printf("\n迷宮沒有路線可以抵達出口\n\n");
    } 
    else if(path > 0)
    {
        printf("\n總共有 %d 條路徑可以抵達出口\n\n", path);
    }
    
    system("pause");
    return 0; 
} 

/* 遞迴函數功能：func = 1 找路徑並輸出路線圖, func = 2 輸出路線座標 */ 
void findPath(char c_maze[SIZE][SIZE], int i, int j, int *path, int func) 
{
    int m, n, x, y;                                                              /* for使用                                                                 */
    char copy_maze[SIZE][SIZE];                                                  /* 使用於複製路線陣列                                                      */ 

    char ch1, ch2;                                                               /* 使用於判斷格子狀態 ch1:現在格子狀態   ch2:左鄰右舍格子狀態              */

    if(func == 1 && c_maze[startI][startJ] != 'X')                               /* 1 : 尋找路徑                                                            */ 
    {
        ch1 = 'W';                                                               /* 'W' : 已經走過此格                                                      */ 
        ch2 = ' ';                                                               /* ' ' : 可行駛的格子                                                      */ 
    }
    else if (func == 2 && c_maze[startI][startJ] != 'X')                         /* 2 : 尋找格子 = 'W'的座標                                                */ 
    {
        ch1 = ' '; 
        ch2 = 'W';
    }
    else
    {
        printf("\n迷宮起點錯誤\n\n");
        *path = -1;
    }
    
    c_maze[i][j] = ch1;                                                          /* 陣列[i][j] = ch1狀態('W', ' ')                                          */ 
																		         /* EX: c_maze[0][0] = 'W', 則必須判斷c_maze[0][0]的右下上左是否為可行駛 ' '*/ 
    /* 判斷四個方向是否可行走或是輸出'W'座標, 迷宮是否在範圍裡 */ 
    if(i < (SIZE - 1) || j < (SIZE - 1))                                    
    {   
	 	/* 向右尋找 */                                                   
        if(c_maze[i][j + 1] == ch2 && (j + 1) != SIZE)                           /* EX: ch1 = 'W', c_maze[0][0] == 'W', 判斷[0][1]是否可行駛, ch2 = ' '    */ 
        {  
			if(func == 2)                                                        /* func = 2 : 輸出座標                                                    */                              
		    {                                            
                printf("(%d, %d)->", i, j);                                      /* 輸出座標                                                               */                        
            }                                                                                 
            findPath(c_maze, i, j + 1, path, func);                              /* func = 1 : 尋找可行駛路線, func = 2 : 尋找已經標記'W'的路線            */                                              
        } 
		                                                
        /* 向下尋找 */                                                   
        if(c_maze[i + 1][j] == ch2 && (i + 1) != SIZE) 
        {                                                 
            if(func == 2)                                 
		    {                                                   
            	printf("(%d, %d)->", i, j);              
            }                  
            findPath(c_maze, i + 1, j, path, func);                                                
        }
		                                                 
        /* 向左尋找 */                                                 
        if(c_maze[i][j - 1] == ch2 && (j - 1) != -1)  
        {                                                 
             if(func == 2)                                 
		    {                                                   
            	printf("(%d, %d)->", i, j);             
		    }        
            findPath(c_maze, i, j - 1, path, func);                                            
        }                                                 
        
		/* 向上尋找 */                                                   
        if(c_maze[i - 1][j] == ch2 && (i - 1) != -1) 
        {                                                 
             if(func == 2)                                 
		    {                                                   
            	printf("(%d, %d)->", i, j);              
            }                                             
			findPath(c_maze, i - 1, j, path, func);                                             
        }                                                                                                         
    }  
                                                       
    /* 座標到達(7,7), 表示走到終點 */                                                      
    else if(i == (SIZE - 1) && j == (SIZE - 1))                             
    {    
         /* 複製走到終點的路線陣列, 主要是記錄'W', 用於輸出路線座標 */                                                  
        for(x = 0; x < SIZE; x++) 
        {                                
        	for(y = 0; y < SIZE; y++)
            {                             
        		copy_maze[x][y] = c_maze[x][y];  
            }                     
        } 
                                                  
		if(func == 1)
    	{	                                  
	        /* 當座標抵達(7,7) 表示有路線 */                                     
	        *path = *path + 1;   
	                                                          
	        /* 顯示路線數 */                                    
	        printf("\nPath %d：", *path);
             
             /* 輸出路線座標 */ 
            findPath(copy_maze , startI, startJ, path, 2);
            
            printf("(%d, %d)\n", i, j);                         
            
            printf("\n■ - 表示行駛路徑\n\n");                                        
	        
	        /* 輸出路線圖 */ 
            for(m = 0; m < SIZE; m++)                            
	        {                                                 
	            for(n = 0; n < SIZE; n++)                        
	            {                                             
	                if(c_maze[m][n] == 'X')                   
					{                                                     
						printf("Ｘ");                                        
					}                                                     
					else if(c_maze[m][n] == 'W')                          
					{                                                     
						printf("■");	                                     
					}                                                     
					else                                                  
					{                                                     
						printf("□");                                        
					}                                                          
	            }                                             
	            printf("\n");                                 
	        }                                                 
	        printf("\n-------------------------------------\n\n");  
	    }                                                 
    }                                                     
    
    /* 當此路不通則取消標記'W' */                                                      
    c_maze[i][j] = ' ';       
        
    return;
}  
