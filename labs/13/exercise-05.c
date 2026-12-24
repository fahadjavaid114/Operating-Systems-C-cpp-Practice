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

void prevent_hold_and_wait()
{
    printf("\nHold and Wait Prevention\n");
    for (int i = 0; i < totalProcesses; i++)
    {
        printf("%s requests: %s and %s\n", processes[i], resources[i], resources[(i + 1) % totalResources]);
        allocation[i] = i; 
        request[i] = (i + 1) % totalResources; 
    }
    printf("All resources requested at once.\n");
    print_process_states(); 
}

void no_preemption_policy()
{
    printf("No Preemption Policy Simulation\n");
    for (int i = 0; i < totalProcesses; i++)
    {
        printf("%s requests %s... \n", processes[i], resources[(i + 1) % totalResources]);
        bool resourceAvailable = false; 
        if (!resourceAvailable)
        {
            printf("Denied. Releasing %s.\n", resources[allocation[i]]);
            allocation[i] = -1; 
        }
    }
    printf("Processes release held resources if new request cannot be fulfilled.\n");
    print_process_states(); 
}

void enforce_resource_ordering()
{
    printf("Enforcing Resource Ordering\n");
    for (int i = 0; i < totalProcesses; i++)
    {
        allocation[i] = i;  
        request[i] = (i + 1) % totalResources; 
        if (allocation[i] < request[i])
        {
            printf("%s: Allowed - %s -> %s\n", processes[i], resources[allocation[i]], resources[request[i]]);
        }
        else
        {
            printf("%s: Denied - violates ordering rule (%s -> %s)\n", processes[i], resources[allocation[i]], resources[request[i]]);
        }
    }
    printf("No circular wait with strict ordering.\n");
    print_process_states();  
}


int main()
{
    printf("Initial State\n");
    for (int i = 0; i < totalProcesses; i++)
    {
        allocation[i] = i;
        request[i] = (i + 1) % totalResources; 
    }
    print_process_states();  
    
    prevent_hold_and_wait();
    no_preemption_policy();
    enforce_resource_ordering();

    return 0;
}
