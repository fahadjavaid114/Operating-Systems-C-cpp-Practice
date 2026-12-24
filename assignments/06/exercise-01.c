#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>

int flag[2] = {0, 0};
int turn, counter = 0;

void enter_critical_section(int self)
{
    int other = 1 - self;
    flag[self] = 1;
    turn = other;
    while (flag[other] && turn == other);
}

void exit_critical_section(int self)
{
    flag[self] = 0;
}

void* thread_func(void* arg)
{
    int id = *(int*)arg;

    for (int i = 0; i < 10; i++)
    {
        enter_critical_section(id);

        counter++;
        printf("Thread %d incremented counter to %d\n", id, counter);

        exit_critical_section(id);
    }

    pthread_exit(NULL);
}

int main()
{
    pthread_t threads[2];
    int ids[2] = {0, 1};

    pthread_create(&threads[0], NULL, thread_func, &ids[0]);
    pthread_create(&threads[1], NULL, thread_func, &ids[1]);

    pthread_join(threads[0], NULL);
    pthread_join(threads[1], NULL);

    printf("\nFinal value of counter: %d\n", counter);

    return 0;
}
