#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define MAX_CUSTOMERS 100
#define MAX_SINGLE 20
#define MAX_4P 8
#define MAX_6P 5
#define MAX_BABY 4
#define MAX_WHEEL 2

/* =======================
   SHARED RESOURCES
   ======================= */
int single_seats = MAX_SINGLE;
int four_taken[MAX_4P] = {0};  // occupied seats per 4P sofa
int six_taken[MAX_6P] = {0};   // occupied seats per 6P sofa
int baby_taken[MAX_BABY] = {0};
int wheelchair_taken[MAX_WHEEL] = {0};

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
    int arrival_time;
    char type[20];
    int party_size;
    int baby_chair;
    int wheel_chair;
    int est_dining_time;
} Customer;

/* =======================
   PRINT WITH COLOR
   ======================= */
void print_event(Customer *c, const char *event, char seat_ids[10][10], int seat_count){
    pthread_t tid = pthread_self();
    int elapsed = (int)(time(NULL) - start_time);

    // ANSI color codes
    char *color = "\033[0m"; // default
    if(strcmp(event,"seated")==0) color="\033[32m";    // green
    else if(strcmp(event,"release")==0) color="\033[31m"; // red
    else if(strcmp(event,"waited")==0) color="\033[33m";  // yellow

    printf("%s[%lu] [%d] [%s] ID:%d | 需求: ",
           color, tid, elapsed, c->type, c->id);

    if(c->party_size==1) printf("1 single_seat");
    else if(c->party_size<=4) printf("%d four_seat_sofa", c->party_size);
    else printf("%d six_seat_sofa", c->party_size);

    if(c->baby_chair) printf(", 1 baby_chair");
    if(c->wheel_chair) printf(", 1 wheelchair");

    printf(" | %s, seat:[", event);
    for(int i=0;i<seat_count;i++){
        printf("%s", seat_ids[i]);
        if(i<seat_count-1) printf(",");
    }
    printf("]");

    // remaining resources
    int free_4P=0, free_6P=0;
    for(int i=0;i<MAX_4P;i++) if(four_taken[i]<4) free_4P++;
    for(int i=0;i<MAX_6P;i++) if(six_taken[i]<6) free_6P++;

    printf(" | 剩餘資源: S=%d, 4P=%d, 6P=%d, B=%d, W=%d\033[0m\n",
           single_seats, free_4P, free_6P, MAX_BABY - baby_taken[0], MAX_WHEEL - wheelchair_taken[0]);
}

/* =======================
   CHECK AVAILABILITY
   ======================= */
int can_seat(Customer *c){
    // Baby chair & wheelchair
    if(c->baby_chair){
        int found=0;
        for(int i=0;i<MAX_BABY;i++) if(!baby_taken[i]) {found=1; break;}
        if(!found) return 0;
    }
    if(c->wheel_chair){
        int found=0;
        for(int i=0;i<MAX_WHEEL;i++) if(!wheelchair_taken[i]) {found=1; break;}
        if(!found) return 0;
    }

    // Single seat
    if(c->party_size==1 && single_seats>=1) return 1;

    // 4P sofa
    if(c->party_size<=4){
        for(int i=0;i<MAX_4P;i++)
            if(four_taken[i]+c->party_size <= 4) return 1;
    }

    // 6P sofa
    if(c->party_size<=6){
        for(int i=0;i<MAX_6P;i++)
            if(six_taken[i]+c->party_size <= 6) return 1;
    }

    return 0;
}

/* =======================
   ALLOCATE SEATS
   ======================= */
int allocate_seats(Customer *c, char seat_ids[10][10]){
    int idx=0;

    // Baby chair
    if(c->baby_chair){
        for(int i=0;i<MAX_BABY;i++){
            if(!baby_taken[i]){
                baby_taken[i]=1;
                sprintf(seat_ids[idx++],"B%02d",i+1);
                break;
            }
        }
    }

    // Wheelchair
    if(c->wheel_chair){
        for(int i=0;i<MAX_WHEEL;i++){
            if(!wheelchair_taken[i]){
                wheelchair_taken[i]=1;
                sprintf(seat_ids[idx++],"W%02d",i+1);
                break;
            }
        }
    }

    // Single seat
    if(c->party_size==1){
        for(int i=0;i<MAX_SINGLE;i++){
            if(single_seats>0 && !single_seats){single_seats--; sprintf(seat_ids[idx++],"S%02d",i+1); break;}
        }
        single_seats--; // reduce global counter
        return idx;
    }

    // 4P sofa
    if(c->party_size<=4){
        for(int i=0;i<MAX_4P;i++){
            if(four_taken[i]+c->party_size <=4){
                for(int p=0;p<c->party_size;p++){
                    four_taken[i]++;
                    sprintf(seat_ids[idx++],"4P%02d-%d",i+1,four_taken[i]);
                }
                break;
            }
        }
    }

    // 6P sofa
    if(c->party_size<=6){
        for(int i=0;i<MAX_6P;i++){
            if(six_taken[i]+c->party_size <=6){
                for(int p=0;p<c->party_size;p++){
                    six_taken[i]++;
                    sprintf(seat_ids[idx++],"6P%02d-%d",i+1,six_taken[i]);
                }
                break;
            }
        }
    }

    return idx;
}

/* =======================
   RELEASE SEATS
   ======================= */
void release_seats(char seat_ids[10][10], int seat_count){
    for(int i=0;i<seat_count;i++){
        if(seat_ids[i][0]=='S'){
            int n; sscanf(seat_ids[i]+1,"%d",&n); single_seats++;
        } else if(seat_ids[i][0]=='4'){
            int sofa,num; sscanf(seat_ids[i]+3,"%d-%d",&sofa,&num);
            four_taken[sofa-1]--;
        } else if(seat_ids[i][0]=='6'){
            int sofa,num; sscanf(seat_ids[i]+3,"%d-%d",&sofa,&num);
            six_taken[sofa-1]--;
        } else if(seat_ids[i][0]=='B'){
            int n; sscanf(seat_ids[i]+1,"%d",&n); baby_taken[n-1]=0;
        } else if(seat_ids[i][0]=='W'){
            int n; sscanf(seat_ids[i]+1,"%d",&n); wheelchair_taken[n-1]=0;
        }
    }
}

/* =======================
   CUSTOMER THREAD
   ======================= */
/* =======================
   CUSTOMER THREAD
   ======================= */
void *customer_thread(void *arg){
    Customer *c=(Customer*)arg;
    char seat_ids[10][10];
    int seat_count;
    int start_eat=-1, end_eat=-1;

    // Wait until arrival_time
    int elapsed = (int)(time(NULL)-start_time);
    if(c->arrival_time>elapsed) sleep(c->arrival_time-elapsed);

    pthread_mutex_lock(&seat_mutex);
    while(!can_seat(c)){
        print_event(c,"waited",seat_ids,0); // wait event
        pthread_cond_wait(&seat_available,&seat_mutex);
    }

    seat_count = allocate_seats(c, seat_ids);

    start_eat = (int)(time(NULL) - start_time);       // waktu mulai makan
    end_eat = start_eat + c->est_dining_time;        // waktu selesai makan

    // print seated + waktu mulai
    printf("\033[32m"); // hijau
    printf("[%lu] [%d] [%s] ID:%d | 需求: ", pthread_self(), elapsed, c->type, c->id);
    if(c->party_size==1) printf("1 single_seat");
    else if(c->party_size<=4) printf("%d four_seat_sofa", c->party_size);
    else printf("%d six_seat_sofa", c->party_size);
    if(c->baby_chair) printf(", 1 baby_chair");
    if(c->wheel_chair) printf(", 1 wheelchair");
    printf(" | seated, seat:[");
    for(int i=0;i<seat_count;i++){
        printf("%s", seat_ids[i]);
        if(i<seat_count-1) printf(",");
    }
    printf("] | StartEat=%ds, EndEat=%ds\033[0m\n", start_eat, end_eat);
    pthread_mutex_unlock(&seat_mutex);

    sleep(c->est_dining_time);

    pthread_mutex_lock(&seat_mutex);
    release_seats(seat_ids,seat_count);

    // print release + waktu selesai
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

    char line[256]; int count=0;
    fgets(line,sizeof(line),fp); // skip header
    while(fgets(line,sizeof(line),fp)){
        line[strcspn(line,"\r\n")]=0;
        if(strlen(line)==0) continue;

        if(sscanf(line,"%d,%d,%19[^,],%d,%d,%d,%d",
                  &customers[count].id,
                  &customers[count].arrival_time,
                  customers[count].type,
                  &customers[count].party_size,
                  &customers[count].baby_chair,
                  &customers[count].wheel_chair,
                  &customers[count].est_dining_time)==7){
            count++;
            if(count>=MAX_CUSTOMERS) break;
        }
    }
    fclose(fp);
    return count;
}

/* =======================
   MAIN
   ======================= */
int main(){
    start_time = time(NULL);

    Customer customers[MAX_CUSTOMERS];
    int n=read_customers("C:\\Users\\lisag\\coding\\test_resource_exhaustion.csv",customers);
    if(n==0){ printf("No customers found or cannot open file.\n"); return 1;}

    pthread_t threads[MAX_CUSTOMERS];
    for(int i=0;i<n;i++) pthread_create(&threads[i],NULL,customer_thread,&customers[i]);
    for(int i=0;i<n;i++) pthread_join(threads[i],NULL);

    printf("\nAll customers served. Restaurant closing.\n");
    return 0;
}
