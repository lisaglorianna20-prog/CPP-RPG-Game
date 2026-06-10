/*
* 利用結構去構成行星，並輸出行星的資訊 
*/
#include <stdio.h>
#include <stdlib.h>
#define STRSIZ 15
#define PLANETNUM 5 // 行星數量預設值為5 

/* 結構和函數各個順序要對，否則會出錯 */
typedef struct{
	int hour;
	int mimute;
}rotation_t;

typedef struct{
	char name[STRSIZ];
	double diameter;
	int moons;
	int orbit_time;
	rotation_t rotation_time;
}planet_t;

int scan_planet(planet_t*);
void printf_planet(planet_t*);
void clearBuffer(); // 清除緩衝區 

int main(void)
{
	planet_t planet[PLANETNUM];	
    	
	if(scan_planet(planet) == 1)
	    printf_planet(planet);
	
	system("pause");
	return 0;
}

int scan_planet(planet_t* plnp)
{	
	for(int i = 0; i < PLANETNUM; i++)
	{           
		printf("請輸入第%d個行星的名稱: ", i + 1);
		gets((plnp + i)->name); 
       		
		/* 判斷輸入是否介於100到10000之間 */			
    	do{         
		      printf("請輸入第%d個行星的半徑(100-10000): ", i + 1);
		      scanf("%lf", &(plnp + i)->diameter); 
		      clearBuffer();
        }while (!((plnp + i)->diameter >= 100 && (plnp + i)->diameter <= 10000));
        
        /* 判斷輸入是否介於0到24之間  */
       	do{         
              printf("請輸入第%d個行星的自轉時間(小時(0-24)): ", i + 1);
		      scanf("%d", &(plnp + i)->rotation_time.hour);
		      clearBuffer();
        }while (!((plnp + i)->rotation_time.hour >= 0 && (plnp + i)->rotation_time.hour <= 24));

        /* 判斷輸入是否介於0到60之間  */
       	do{         
		      printf("請輸入第%d個行星的自轉時間(分鐘(0-60)): ", i + 1);
		      scanf("%d", &(plnp + i)->rotation_time.mimute); 
		      clearBuffer();
        }while (!((plnp + i)->rotation_time.mimute >= 0 && (plnp + i)->rotation_time.mimute <= 60));

		printf("\n");
        		
		plnp[i].moons = rand() % 33;
		plnp[i].orbit_time = rand() % 9 + 2;	
	}
		
	return 1;
}

void printf_planet(planet_t* plnp)
{
	for(int i = 0; i < PLANETNUM; i++)
	{
		printf("第%d個行星名稱為 %s\n", i + 1, (plnp + i)->name);
		printf("第%d個行星半徑(100-10000): %lf 公里\n", i + 1, (plnp + i)->diameter);
		printf("第%d個行星衛星有 %d 顆\n", i + 1, (plnp + i)->moons);
		printf("第%d個行星公轉 %d 年\n", i + 1, (plnp + i)->orbit_time);
		printf("第%d個行星自轉 %d 小時 %d 分\n", i + 1, (plnp + i)->rotation_time.hour, (plnp + i)->rotation_time.mimute);
		printf("\n");
	}	
}

void clearBuffer()
{
	char c = ' ';
	
	/* 不斷的去讀取緩衝區的內容，直到讀到'\n'即為結束 */
	while(c != '\n') 
		scanf("%c", &c);
}



