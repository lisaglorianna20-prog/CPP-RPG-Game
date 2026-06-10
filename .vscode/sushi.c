#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define MAX_CUSTOMERS 100
#define MAX_SEAT_ID 20

/* =======================
   SHARED RESOURCES
   ======================= */
int single_seats = 20;
int four_seat_sofas = 8;
int six_seat_sofas = 5;
int baby_chairs = 4;
int wheelchair_spots = 2;

/* =======================
   RESOURCE TRACKING
   ======================= */
int single_taken[20] = {0};
int four_taken[8] = {0};
int six_taken[5] = {0};
int baby_taken[4] = {0};
int wheelchair_taken[2] = {0};

/* =======================
   SYNCHRONIZATION
   ======================= */
pthread_mutex_t seat_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t seat_available = PTHREAD_COND_INITIALIZER;

time_t start_time;

/* =======================
   CUSTOMER STRUCT
   ======================= */
typedef struct {
    int id;
    int party_size;
    int baby_chair;
    int wheel_chair;
    int dining_time;
} Customer;

/* =======================
   UTILITY: GET RESOURCE TYPE
   ======================= */
const char* customer_type(Customer *c){
    if(c->baby_chair) return "WITH_BABY";
    else if(c->wheel_chair) return "WHEELCHAIR";
    else return "INDIVIDUAL";
}

/* =======================
   PRINT EVENT
   ======================= */
void print_event(Customer *c, const char *event, char seat_ids[10][5], int seat_count){
    pthread_t tid = pthread_self();
    int elapsed = (int)(time(NULL) - start_time);

    printf("[%lu] [%d] [%s] ID: %d | 需求: ", tid, elapsed, customer_type(c), c->id);

    if(c->party_size==1) printf("1 single_seat");
    else if(c->party_size<=4) printf("%d four_seat_sofa", c->party_size);
    else printf("%d six_seat_sofa", c->party_size);

    if(c->baby_chair) printf(", 1 baby_chair");
    if(c->wheel_chair) printf(", 1 wheelchair");

    printf(" | %s, id:[", event);
    for(int i=0;i<seat_count;i++){
        printf("%s", seat_ids[i]);
        if(i<seat_count-1) printf(",");
    }
    printf("]");

    printf(" | 剩餘資源: S=%d, 4P=%d, 6P=%d, B=%d, W=%d\n",
           single_seats, four_seat_sofas, six_seat_sofas, baby_chairs, wheelchair_spots);
}

/* =======================
   CHECK AVAILABILITY
   ======================= */
int can_seat(Customer *c) {
    if (c->baby_chair && baby_chairs<1) return 0;
    if (c->wheel_chair && wheelchair_spots<1) return 0;
    if(c->party_size==1 && single_seats>=1) return 1;
    if(c->party_size<=4 && four_seat_sofas>=1) return 1;
    if(c->party_size<=6 && six_seat_sofas>=1) return 1;
    if(c->party_size==4 && single_seats>=4) return 1;
    return 0;
}

/* =======================
   ALLOCATE SEATS
   ======================= */
int allocate_seats(Customer *c, char seat_ids[10][5]){
    int idx=0;
    if(c->baby_chair){
        for(int i=0;i<4;i++){
            if(!baby_taken[i]){
                baby_taken[i]=1;
                sprintf(seat_ids[idx++],"B%02d",i+1);
                baby_chairs--;
                break;
            }
        }
    }
    if(c->wheel_chair){
        for(int i=0;i<2;i++){
            if(!wheelchair_taken[i]){
                wheelchair_taken[i]=1;
                sprintf(seat_ids[idx++],"W%02d",i+1);
                wheelchair_spots--;
                break;
            }
        }
    }

    if(c->party_size==1){
        for(int i=0;i<20;i++){
            if(!single_taken[i]){
                single_taken[i]=1;
                sprintf(seat_ids[idx++],"S%02d",i+1);
                single_seats--;
                break;
            }
        }
    } else if(c->party_size<=4 && four_seat_sofas>0){
        for(int i=0;i<8;i++){
            if(!four_taken[i]){
                four_taken[i]=1;
                sprintf(seat_ids[idx++],"4P%02d",i+1);
                four_seat_sofas--;
                break;
            }
        }
    } else if(c->party_size<=6 && six_seat_sofas>0){
        for(int i=0;i<5;i++){
            if(!six_taken[i]){
                six_taken[i]=1;
                sprintf(seat_ids[idx++],"6P%02d",i+1);
                six_seat_sofas--;
                break;
            }
        }
    } else if(c->party_size==4){
        int count=0;
        for(int i=0;i<20 && count<4;i++){
            if(!single_taken[i]){
                single_taken[i]=1;
                sprintf(seat_ids[idx++],"S%02d",i+1);
                single_seats--;
                count++;
            }
        }
    }
    return idx; // jumlah seat yang dialokasikan
}

/* =======================
   RELEASE SEATS
   ======================= */
void release_seats(char seat_ids[10][5], int seat_count){
    for(int i=0;i<seat_count;i++){
        if(seat_ids[i][0]=='S'){
            int n;
            sscanf(seat_ids[i]+1,"%d",&n);
            single_taken[n-1]=0; single_seats++;
        } else if(seat_ids[i][0]=='4'){
            int n;
            sscanf(seat_ids[i]+3,"%d",&n);
            four_taken[n-1]=0; four_seat_sofas++;
        } else if(seat_ids[i][0]=='6'){
            int n;
            sscanf(seat_ids[i]+3,"%d",&n);
            six_taken[n-1]=0; six_seat_sofas++;
        } else if(seat_ids[i][0]=='B'){
            int n;
            sscanf(seat_ids[i]+1,"%d",&n);
            baby_taken[n-1]=0; baby_chairs++;
        } else if(seat_ids[i][0]=='W'){
            int n;
            sscanf(seat_ids[i]+1,"%d",&n);
            wheelchair_taken[n-1]=0; wheelchair_spots++;
        }
    }
}

/* =======================
   CUSTOMER THREAD
   ======================= */
void *customer_thread(void *arg){
    Customer *c=(Customer*)arg;
    char seat_ids[10][5];
    int seat_count;

    pthread_mutex_lock(&seat_mutex);
    while(!can_seat(c)){
        print_event(c,"waited",seat_ids,0);
        pthread_cond_wait(&seat_available,&seat_mutex);
    }
    seat_count=allocate_seats(c,seat_ids);
    print_event(c,"seated",seat_ids,seat_count);
    pthread_mutex_unlock(&seat_mutex);

    sleep(c->dining_time);

    pthread_mutex_lock(&seat_mutex);
    release_seats(seat_ids,seat_count);
    print_event(c,"release",seat_ids,seat_count);
    pthread_cond_broadcast(&seat_available);
    pthread_mutex_unlock(&seat_mutex);

    return NULL;
}

/* =======================
   READ CUSTOMERS
   ======================= */
int read_customers(const char *filename, Customer customers[]){
    FILE *fp=fopen(filename,"r");
    if(!fp){ perror("Cannot open file"); return 0;}
    int count=0;
    while(fscanf(fp,"%d %d %d %d %d",
                 &customers[count].id,
                 &customers[count].party_size,
                 &customers[count].baby_chair,
                 &customers[count].wheel_chair,
                 &customers[count].dining_time)==5){
        count++;
        if(count>=MAX_CUSTOMERS) break;
    }
    fclose(fp);
    return count;
}

/* =======================
   MAIN FUNCTION
   ======================= */
int main(){
    start_time=time(NULL);
    Customer customers[MAX_CUSTOMERS];
    int n=read_customers("input.txt",customers);
    if(n==0){printf("No customers found.\n"); return 1;}

    pthread_t threads[MAX_CUSTOMERS];
    for(int i=0;i<n;i++){
        pthread_create(&threads[i],NULL,customer_thread,&customers[i]);
    }
    for(int i=0;i<n;i++){
        pthread_join(threads[i],NULL);
    }
    printf("\nAll customers served. Restaurant closing.\n");
    return 0;
}
