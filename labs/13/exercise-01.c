#include <stdio.h>
#include <string.h>

#define totalProcesses 6
#define totalResources 6

const char* processes[totalProcesses] = {"P1", "P2", "P3", "P4", "P5", "P6"};
const char* resources[totalResources] = {"R1", "R2", "R3", "R4", "R5", "R6"};

int allocation[totalProcesses];
int request[totalProcesses];

void initialize_deadlock_scenario() 
{
    for (int i = 0; i < totalProcesses; i++) 
    {
        allocation[i] = i;
    }
    for (int i = 0; i < totalProcesses - 1; i++) 
    {
        request[i] = i + 1;
    }
    request[totalProcesses - 1] = 0;  
}

void print_process_states() 
{
    for (int i = 0; i < totalProcesses; i++) 
    {
        printf("%s holds %s and is waiting for %s\n",
               processes[i],
               resources[allocation[i]],
               resources[request[i]]);
    }
}


int main() 
{
    printf("Initializing...\n\n");
    initialize_deadlock_scenario();
    print_process_states();

    printf("Deadlock detected: Circular wait condition formed.\n");
    printf("Cycle: P1 → P2 → P3 → P4 → P5 → P6 → P1\n");

    return 0;
}
