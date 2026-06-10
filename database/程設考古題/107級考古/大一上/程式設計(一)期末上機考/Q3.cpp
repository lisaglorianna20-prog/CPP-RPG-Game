/*
 * Program for using struct to inputting planets information              Data:2015/1/12
 */
 
#include <stdio.h>
#include <stdlib.h>
 
#define STRSIZ 15
#define NUM 2 

typedef struct
{
	int hour;                          /* 0-24                                    */
	int minute;                        /* 0-60                                    */
} rotation_t;

typedef struct
{
	char name[STRSIZ];                 /* A-Z,a-z,0-9                             */
	double diameter;                   /* 100-10000                               */
	int moons;                         /* 0-32                                    */
	int orbit_time;                    /* 2-10                                    */
	rotation_t rotation_time; 	 
} planet_t;


int scan_planet(planet_t *plnp);
void print_planet(planet_t *plnp);
void cleanBuffer(); 
 
int main()
{
	planet_t planet[NUM], planetBin[NUM];                                       /* define planet_t array                   */
    FILE *binW, *binR;
    
    /* open file */
    binW = fopen("planet.bin","wb");
    binR = fopen("planet.bin","rb");
    
    /* determine file is exist or not */
    if(binW == NULL || binR == NULL)
    {
        printf("File error!!!");
    }	
    
    for(int i = 0; i < NUM; i++)
    {
	   if(scan_planet(planet) == 1)                                             /* if information is correct that return 1 */
	   {
            /* write information into binary file */
       		fwrite(planet, sizeof(planet_t), NUM, binW);	
       }    	
    }
    /* close file */
    fclose(binW);
    
    for(int i = 0; i < NUM; i++)
    {
    		/* read binary file */
       		fread(planetBin, sizeof(planet_t), NUM, binR);
			print_planet(planetBin);
	}
			
    /* close file */
    fclose(binR);
    
 	system("pause");
 	return 0;
}

/* input information */
int scan_planet(planet_t *plnp)
{
	int status = 0;
	
    /* input planet's name */
    printf("\n Please input planet's name : ");
    scanf("%s", (*plnp).name);
    
    /* input planet's diameter */
    do{
           cleanBuffer();                                                       /* clear buffer                             */
           printf(" Please input planet's diameter in km(100-10000) : "); 
           status = scanf("%lf", &(*plnp).diameter);
    }while(status != 1 || (*plnp).diameter < 100 || (*plnp).diameter > 10000);  /* if the value is invalid range : re-input */ 
    
    /* input planet's rotation time in hour */   
    do{
           cleanBuffer();
           printf(" Please input planet's rotation time in hour(0-24) : "); 
           status = scanf("%d", &(*plnp).rotation_time.hour);
    }while(status != 1 || (*plnp).rotation_time.hour < 0 || (*plnp).rotation_time.hour > 24);
    
    /* input planet's rotation time in minute */
    do{
           cleanBuffer();
           printf(" Please input planet's rotation time in minute(0-60) : "); 
           status = scanf("%d", &(*plnp).rotation_time.minute);
    }while(status != 1 || (*plnp).rotation_time.minute < 0 || (*plnp).rotation_time.minute > 60);
    
    /* input planet's moons */
    do{
           cleanBuffer();
           printf(" Please input planet's moons(0-32) : "); 
           status = scanf("%d", &(*plnp).moons);
    }while(status != 1 || (*plnp).moons < 0 || (*plnp).moons > 32);
    
    /* input planet's orbit time */
    do{
           cleanBuffer();
           printf(" Please input planet's orbit time(2-10) : "); 
           status = scanf("%d", &(*plnp).orbit_time);
    }while(status != 1 || (*plnp).orbit_time < 2 || (*plnp).orbit_time > 10);
    
	return 1;
}

/* print information */
void print_planet(planet_t *plnp)
{
	printf(" \n This planet is %s\n", (*plnp).name);
	printf(" Equatorial diameter: %.0f km\n", (*plnp).diameter);
	printf(" Time to complete one rotation on axis: %d hours %d minutes\n", (*plnp).rotation_time.hour, (*plnp).rotation_time.minute);
    printf(" Number of moons: %d\n", (*plnp).moons);
	printf(" Time to complete one orbit of the sum: %d years\n", (*plnp).orbit_time);
	
}

/* clean the buffer */
void cleanBuffer()
{
     char c = ' ';
     while(c != '\n')
     {
             scanf("%c", &c);
     }    
}
