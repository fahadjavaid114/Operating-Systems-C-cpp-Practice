#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>
#include <limits.h>

#define numP 5
#define numR 3

int available[numR] = {10, 5, 7};
int maximum[numP][numR];
int allocation[numP][numR] = {0};
int need[numP][numR];
bool isActive[numP] = {true, true, true, true, true};
int priorities[numP] = {2, 1, 4, 3, 5}; 

pthread_mutex_t lock;
bool simulation_running = true;

int min(int a, int b)
{
    return a < b ? a : b;
}

bool is_safe()
{
    int work[numR];
    bool finish[numP] = {false};

    for (int i = 0; i < numR; i++)
    {
        work[i] = available[i];
    }
    while (1)
    {
        bool found = false;
        for (int i = 0; i < numP; i++)
        {
            if (isActive[i] && !finish[i])
            {
                bool can_finish = true;
                for (int j = 0; j < numR; j++)
                {
                    if (need[i][j] > work[j])
                    {
                        can_finish = false;
                        break;
                    }
                }
                if (can_finish)
                {
                    for (int j = 0; j < numR; j++)
                    {
                        work[j] += allocation[i][j];
                    }
                    finish[i] = true;
                    found = true;
                }
            }
        }
        if (!found) break;
    }
    for (int i = 0; i < numP; i++)
    {
        if (isActive[i] && !finish[i])
        {
            return false;
        }
    }
    return true;
}

void request_resources(int pid)
{
    pthread_mutex_lock(&lock);

    if (!isActive[pid])
    {
        pthread_mutex_unlock(&lock);
        return;
    }
    int request[numR];
    
    for (int i = 0; i < numR; i++)
        request[i] = rand() % (need[pid][i] + 1);

    bool can_grant = true;
    for (int i = 0; i < numR; i++)
        if (request[i] > available[i])
        {
            can_grant = false;
            break;
        }
    if (!can_grant)
    {
        pthread_mutex_unlock(&lock);
        return;
    }
    for (int i = 0; i < numR; i++)
    {
        available[i] -= request[i];
        allocation[pid][i] += request[i];
        need[pid][i] -= request[i];
    }
    if (!is_safe())
        for (int i = 0; i < numR; i++)
        {
            available[i] += request[i];
            allocation[pid][i] -= request[i];
            need[pid][i] += request[i];
        }
    pthread_mutex_unlock(&lock);
}

void release_resources(int pid)
{
    pthread_mutex_lock(&lock);

    if (!isActive[pid])
    {
        pthread_mutex_unlock(&lock);
        return;
    }
    for (int i = 0; i < numR; i++)
    {
        int release = rand() % (allocation[pid][i] + 1);
        allocation[pid][i] -= release;
        available[i] += release;
        need[pid][i] += release;
    }
    pthread_mutex_unlock(&lock);
}

void detect_and_resolve_deadlock()
{
    pthread_mutex_lock(&lock);

    if (is_safe())
    {
        pthread_mutex_unlock(&lock);
        return;
    }
    printf("\nDeadlock detected!\nDeadlocked processes: ");
    int deadlocked[numP];
    int count = 0;

    int work[numR];
    bool finish[numP] = {false};

    for (int i = 0; i < numR; i++)
        work[i] = available[i];

    while (1)
    {
        bool found = false;
        for (int i = 0; i < numP; i++)
            if (isActive[i] && !finish[i])
            {
                bool can_finish = true;
                for (int j = 0; j < numR; j++)
                {
                    if (need[i][j] > work[j])
                    {
                        can_finish = false;
                        break;
                    }
                }
                if (can_finish)
                {
                    for (int j = 0; j < numR; j++)
                    {
                        work[j] += allocation[i][j];
                    }
                    finish[i] = true;
                    found = true;
                }
            }
        if (!found) break;
    }

    for (int i = 0; i < numP; i++)
    {
        if (isActive[i] && !finish[i])
        {
            printf("P%d ", i);
            deadlocked[count++] = i;
        }
    }
    int victim = -1;
    int min_priority = INT_MAX;
    for (int i = 0; i < count; i++)
    {
        int pid = deadlocked[i];
        if (priorities[pid] < min_priority)
        {
            min_priority = priorities[pid];
            victim = pid;
        }
    }
    if (victim != -1)
    {
        printf("\nTerminating Process P%d (Priority %d) to resolve deadlock\n", victim, priorities[victim]);
        for (int i = 0; i < numR; i++)
        {
            available[i] += allocation[victim][i];
            allocation[victim][i] = 0;
            need[victim][i] = 0;
        }
        isActive[victim] = false;
    }
    pthread_mutex_unlock(&lock);
}

void* process_thread(void* arg)
{
    int pid = *(int*)arg;

    while (simulation_running && isActive[pid])
    {
        request_resources(pid);
        usleep(5);
        release_resources(pid);
        usleep(5);
    }
    printf("Process P%d terminated.\n", pid);
    return NULL;
}

void* deadlock_detector(void* arg)
{
    while (simulation_running)
    {
        sleep(2);
        detect_and_resolve_deadlock();
    }
    return NULL;
}




int main()
{
    pthread_t threads[numP];
    pthread_t detector;

    pthread_mutex_init(&lock, NULL);
    srand(time(NULL));
    for (int i = 0; i < numP; i++)
    {
        for (int j = 0; j < numR; j++)
        {
            maximum[i][j] = 1 + rand() % (available[j]);
            need[i][j] = maximum[i][j];
        }
    }
    int ids[numP];
    for (int i = 0; i < numP; i++)
    {
        ids[i] = i;
        pthread_create(&threads[i], NULL, process_thread, &ids[i]);
    }
    pthread_create(&detector, NULL, deadlock_detector, NULL);

    sleep(20);
    simulation_running = false;
    
    for (int i = 0; i < numP; i++)
        pthread_join(threads[i], NULL);

    pthread_join(detector, NULL);
    pthread_mutex_destroy(&lock);
    
    printf("Simulation finished.\n");
    
    return 0;
}
