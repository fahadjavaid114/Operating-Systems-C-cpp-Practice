#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 5
#define THINKING 0
#define HUNGRY 1
#define EATING 2
#define CYCLES 3 // Each philosopher will eat CYCLES times

int st[N];
int ph[N] = {0, 1, 2, 3, 4};

sem_t mutex;
sem_t S[N];

void test(int i)
{
    if (st[i] == HUNGRY &&
        st[(i + 4) % N] != EATING &&
        st[(i + 1) % N] != EATING)
    {
        st[i] = EATING;
        printf("Philosopher %d starts Eating\n", i + 1);
        sem_post(&S[i]);
    }
}

void take_chopsticks(int i)
{
    sem_wait(&mutex);
    st[i] = HUNGRY;
    printf("Philosopher %d is HUNGRY and tries to pick up Chopsticks\n", i + 1);
    test(i);
    sem_post(&mutex);
    sem_wait(&S[i]);
}

void put_chopsticks(int i)
{
    sem_wait(&mutex);
    st[i] = THINKING;
    printf("Philosopher %d puts down Chopsticks and starts Thinking\n", i + 1);
    test((i + 4) % N);
    test((i + 1) % N);
    sem_post(&mutex);
}

void* philosopher(void* num)
{
    int i = *(int*)num;

    for (int c = 0; c < CYCLES; c++)
    {
        printf("Philosopher %d is THINKING\n", i + 1);
        sleep(1); // Short thinking time

        take_chopsticks(i);

        printf("Philosopher %d is EATING\n", i + 1);
        sleep(1); // Short eating time

        put_chopsticks(i);
    }

    printf("Philosopher %d is done eating %d times. Exiting...\n", i + 1, CYCLES);
    return NULL;
}

int main()
{
    pthread_t thread_id[N];

    sem_init(&mutex, 0, 1);
    for (int i = 0; i < N; i++)
        sem_init(&S[i], 0, 0);

    for (int i = 0; i < N; i++)
        pthread_create(&thread_id[i], NULL, philosopher, &ph[i]);

    for (int i = 0; i < N; i++)
        pthread_join(thread_id[i], NULL);

    printf("All philosophers are done. Simulation complete.\n");
    return 0;
}
