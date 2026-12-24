#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 5
#define NUM_PRODUCERS 3
#define NUM_CONSUMERS 2
#define MAX_ITEMS 4

int buffer[BUFFER_SIZE];
int in = 0, out = 0, produced_count = 0, consumed_count = 0;

pthread_mutex_t mutex;
sem_t empty;
sem_t full;

void* producer(void* arg)
{
    int id = *((int*)arg);
    while (produced_count < MAX_ITEMS)
    {
        int item = rand() % 100;

        sem_wait(&empty);             
        pthread_mutex_lock(&mutex);   

        buffer[in] = item;
        printf("Producer %d Produced: %d\n", id, item);
        in = (in + 1) % BUFFER_SIZE;
        produced_count++;

        pthread_mutex_unlock(&mutex); 
        sem_post(&full);              
        sleep(rand() % 2 + 1);        
    }
    return NULL;
}

void* consumer(void* arg)
{
    int id = *((int*)arg);
    while (consumed_count < MAX_ITEMS)
    {
        sem_wait(&full);              
        pthread_mutex_lock(&mutex);   

        int item = buffer[out];
        printf("Consumer %d Consumed: %d\n", id, item);
        out = (out + 1) % BUFFER_SIZE;
        consumed_count++;

        pthread_mutex_unlock(&mutex);
        sem_post(&empty);           

        sleep(rand() % 2 + 1);        
    }
    return NULL;
}


int main()
{
    pthread_t producers[NUM_PRODUCERS], consumers[NUM_CONSUMERS];
    int prod_ids[NUM_PRODUCERS], cons_ids[NUM_CONSUMERS];

    pthread_mutex_init(&mutex, NULL);
    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);

    for (int i = 0; i < NUM_PRODUCERS; i++)
    {
        prod_ids[i] = i;
        pthread_create(&producers[i], NULL, producer, &prod_ids[i]);
    }
    for (int i = 0; i < NUM_CONSUMERS; i++)
    {
        cons_ids[i] = i;
        pthread_create(&consumers[i], NULL, consumer, &cons_ids[i]);
    }
    for (int i = 0; i < NUM_PRODUCERS; i++)
        pthread_join(producers[i], NULL);
    for (int i = 0; i < NUM_CONSUMERS; i++)
        pthread_join(consumers[i], NULL);

    pthread_mutex_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);

    return 0;
}
