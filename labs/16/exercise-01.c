#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define N 5           
#define entryTries 3 

int entry_count = 0;
int waiting_count = 0;
int threads_alive = N;

sem_t section_slots;     
sem_t entry_count_lock;  
sem_t waiting_count_lock;
sem_t pause_gate;        
sem_t queue;             
sem_t threads_alive_lock;
sem_t all_threads_ready; 

void random_sleep(int max_milliseconds) 
{
    struct timespec ts;
    ts.tv_sec = 0;
    ts.tv_nsec = (rand() % max_milliseconds) * 1000000; 
    nanosleep(&ts, NULL);
}

void* thread_function(void* arg) 
{
    int thread_id = *((int*)arg);
    sem_wait(&all_threads_ready);
    sem_post(&all_threads_ready); 
    
    for (int i = 0; i < entryTries; i++) 
    {
        printf("Thread %d wants to enter critical section\n", thread_id);
        
        sem_wait(&waiting_count_lock);
        waiting_count++;
        sem_post(&waiting_count_lock);
        sem_wait(&queue);
        sem_wait(&waiting_count_lock);
        waiting_count--;
        sem_post(&waiting_count_lock);
        sem_wait(&pause_gate);
        sem_wait(&section_slots);
        sem_wait(&entry_count_lock);
        
        int global_entry = entry_count;
        entry_count++;
        int need_pause = (entry_count % 3 == 0);
        sem_post(&entry_count_lock);
        sem_post(&pause_gate);

        printf("Thread %d entered critical section (entry #%d)\n", thread_id, global_entry + 1);
        random_sleep(500); 
        printf("Thread %d leaving critical section\n", thread_id);
        sem_post(&section_slots);
        
        if (need_pause) 
        {
            printf("\n*** SYSTEM PAUSE TRIGGERED AFTER ENTRY #%d ***\n", global_entry + 1);
            
            sem_wait(&pause_gate);
            sleep(1);
            
            printf("*** SYSTEM PAUSE COMPLETE, RESUMING OPERATIONS ***\n\n");
            sem_post(&pause_gate);
        }
        random_sleep(300); 
    }
    
    sem_wait(&threads_alive_lock);
    threads_alive--;
    sem_post(&threads_alive_lock);
    
    free(arg); 
    return NULL;
}



int main() 
{
    pthread_t threads[N];
    int *thread_ids[N];
    srand(time(NULL));
    sem_init(&section_slots, 0, 2);       
    sem_init(&entry_count_lock, 0, 1);    
    sem_init(&waiting_count_lock, 0, 1);  
    sem_init(&pause_gate, 0, 1);          
    sem_init(&queue, 0, 0);               
    sem_init(&threads_alive_lock, 0, 1);  
    sem_init(&all_threads_ready, 0, 0);   
    
    printf("Creating %d threads...\n", N);
    
    for (int i = 0; i < N; i++) 
    {
        thread_ids[i] = malloc(sizeof(int));
        *thread_ids[i] = i;
        if (pthread_create(&threads[i], NULL, thread_function, thread_ids[i]) != 0) 
        {
            perror("Failed to create thread");
            return 1;
        }
    }
    printf("All threads created. Starting execution...\n");
    
    sem_post(&all_threads_ready);
    while (1) 
    {
        sem_wait(&threads_alive_lock);
        int current_alive = threads_alive;
        sem_post(&threads_alive_lock);
        
        if (current_alive == 0) 
        {
            break; 
        }
        sem_wait(&waiting_count_lock);
        int current_waiting = waiting_count;
        sem_post(&waiting_count_lock);
        
        if (current_waiting > 0) 
        {
            sem_post(&queue);
            usleep(50000); 
        } 
        else 
        {
            usleep(100000); 
        }
    }
    for (int i = 0; i < N; i++) 
    {
        pthread_join(threads[i], NULL);
    }
    printf("All threads have completed execution\n");
    
    sem_destroy(&section_slots);
    sem_destroy(&entry_count_lock);
    sem_destroy(&waiting_count_lock);
    sem_destroy(&pause_gate);
    sem_destroy(&queue);
    sem_destroy(&threads_alive_lock);
    sem_destroy(&all_threads_ready);
    
    return 0;
}
