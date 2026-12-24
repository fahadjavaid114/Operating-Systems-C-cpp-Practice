#include <stdio.h>
#include <stdbool.h>

#define totalProcesses 6
#define totalResources 6

const char* processes[totalProcesses] = {"P1", "P2", "P3", "P4", "P5", "P6"};
const char* resources[totalResources] = {"R1", "R2", "R3", "R4", "R5", "R6"};

int allocation[totalProcesses];
int request[totalProcesses];

void print_process_states()
{
    printf("Current Process States\n");
    for (int i = 0; i < totalProcesses; i++)
    {
        printf("%s holds %s and is waiting for %s\n",
               processes[i],
               resources[allocation[i]],
               resources[request[i]]);
    }
}

void preempt_resources()
{
    printf("Preempting Resources\n");
    for (int i = 0; i < totalProcesses; i++)
    {
        printf("%s is preempting resource %s.\n", processes[i], resources[allocation[i]]);
        allocation[i] = -1;  
        request[i] = -1;     
    }
    printf("Resources preempted from all processes.\n");
    print_process_states();  
}

void rollback_processes()
{
    printf("Rolling Back Processes\n");
    for (int i = 0; i < totalProcesses; i++)
    {
        printf("%s is rolled back. Releasing resource %s.\n", processes[i], resources[allocation[i]]);
        allocation[i] = -1;  
        request[i] = -1;     
    }
    printf("All processes rolled back to safe state.\n");
    print_process_states();  
}

void terminate_processes()
{
    printf("Terminating Processes\n");
    for (int i = 0; i < 3; i++)  
    {
        printf("%s is terminated.\n", processes[i]);
        allocation[i] = -1; 
        request[i] = -1;    
    }
    printf("Processes P1, P2, P3 terminated.\n");
    print_process_states();  
}


int main()
{
    printf("Initial System State\n");
    for (int i = 0; i < totalProcesses; i++)
    {
        allocation[i] = i;
        request[i] = (i + 1) % totalResources;  
    }
    print_process_states(); 
    
    preempt_resources();
    rollback_processes();
    terminate_processes();

    return 0;
}
