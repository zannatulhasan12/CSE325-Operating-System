#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>
#include<unistd.h>
#include<semaphore.h>
#include<sys/wait.h>

#define n 5 

sem_t turn[n];
pthread_mutex_t report_lock= PTHREAD_MUTEX_INITIALIZER;
int sections_done=0;
char artist_name[n][20]={"Alice","James","Bob","David","Sophia"};
char section_name[n][20]={"Sky","Mountains","River","Trees","Flowers"};

//thread function for all artists
void *paint(void* arg)
{
    int id=*(int *)arg; //artist id
    sem_wait(&turn[id]); //wait for turn
    printf("\n>> %s has started painting %s\n",artist_name[id],section_name[id]);
    sleep(2);
    printf(">>%s has finished painting %s\n",artist_name[id],section_name[id]);
    printf("..%s is waiting for  the paint to dry..\n",artist_name[id]);
    sleep(4); //wait for paint to dry
    printf("  %s's %s is now completely dry!\n",artist_name[id],section_name[id]);
    
    pthread_mutex_lock(&report_lock); //lock progress report
    sections_done++;  //completed sections
    printf("\n [Progress] %d out of %d sections completed\n",sections_done, n); //update progress
    pthread_mutex_unlock(&report_lock);

    if(id+1<n){
        sem_post(&turn[id+1]);
    }
    return NULL;
}

//process 1: PREPARATION
void preparation(){
    printf("\n----------------------------------------\n        STAGE 1: PREPARATION\n----------------------------------------\n");
    printf("  Preparing the canvas...\n");
    sleep(2);  //simulate preparation
    printf("  Canvas is ready!\n");

}

//process 2: PAINTING
void painting(){
    pthread_t t[n]; //array of 5 threads
    int id[n];
    printf("\n----------------------------------------\n        STAGE 2: PAINTING\n----------------------------------------\n");
    for(int i=0;i<n;i++){
        sem_init(&turn[i],0,0); //initialize all semaphores
    }
    sem_post(&turn[0]); //first turn for alice
    for(int i=0;i<n;i++){
        id[i]=i;
        pthread_create(&t[i],NULL,paint,&id[i]); //artist thread
    }
    for(int i=0;i<n;i++){
        pthread_join(t[i],NULL);
    }
    for(int i=0;i<n;i++){
        sem_destroy(&turn[i]);
    }
    printf("\n  All %d sections are painted and dry!\n",n);
}

//process 3: FINISHING
void finishing(){
    printf("\n----------------------------------------\n        STAGE 3: FINISHING\n----------------------------------------\n");
    printf("\n  Applying finishing touches\n");
    sleep(2);
    printf("\n  Artwork complete!!\n");

}
int main(){
    int pid;
    printf("\n----------------------------------------\n      ACRYLIC PAINTING PROJECT\n----------------------------------------\n");
    pid=fork(); //preparation process
    if(pid==0){
        preparation();
        exit(0);//terminate child
    }
    wait(NULL); 
    pid=fork(); //painting process
     if(pid==0){
        painting();
        exit(0);//terminate child
    }
    wait(NULL); 
     pid=fork(); //finishing process
     if(pid==0){
        finishing();
        exit(0);//terminate child
    }
    wait(NULL); 

    printf("\n----------------------------------------\n      PROJECT COMPLETED SUCCESSFULLY!\n    All 5 artists finished their work.\n----------------------------------------\n");
    return 0;
}


