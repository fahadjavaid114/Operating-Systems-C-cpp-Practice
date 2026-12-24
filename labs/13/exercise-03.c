#include <stdio.h>
#include <stdbool.h>

#define totalProcesses 6
#define totalResources 6

const char* processes[totalProcesses] = {"P1", "P2", "P3", "P4", "P5", "P6"};
const char* resources[totalResources] = {"R1", "R2", "R3", "R4", "R5", "R6"};

int allocation[totalProcesses];
int request[totalProcesses];
int waitForGraph[totalProcesses][totalProcesses]; 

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

void build_wait_for_graph()
{
    for (int i = 0; i < totalProcesses; i++)
    {
        int requestedResource = request[i];
        for (int j = 0; j < totalProcesses; j++)
        {
            if (allocation[j] == requestedResource)
            {
                waitForGraph[i][j] = 1; // Pi waits for Pj
            }
        }
    }
}

void visualize_resource_allocation_graph()
{
    printf("Resource Allocation Graph\n");
    for (int i = 0; i < totalProcesses; i++)
    {
        int heldResource = allocation[i];
        int wantedResource = request[i];

        printf("%s <- %s\n", processes[i], resources[heldResource]);
        printf("%s -> %s\n", processes[i], resources[wantedResource]);
    }

    printf("\nWait-For Graph (WFG)\n");
    for (int i = 0; i < totalProcesses; i++)
    {
        for (int j = 0; j < totalProcesses; j++)
        {
            if (waitForGraph[i][j])
            {
                printf("%s -> %s\n", processes[i], processes[j]);
            }
        }
    }

    printf("\nHighlighted Deadlock Cycle:\n");
    printf("P1 → P2 → P3 → P4 → P5 → P6 → P1\n");
}

bool dfs_cycle_detection(int node, bool visited[], bool recursionStack[])
{
    if (!visited[node])
    {
        visited[node] = true;
        recursionStack[node] = true;

        for (int neighbor = 0; neighbor < totalProcesses; neighbor++)
        {
            if (waitForGraph[node][neighbor])
            {
                if (!visited[neighbor] && dfs_cycle_detection(neighbor, visited, recursionStack))
                    return true;
                else if (recursionStack[neighbor])
                    return true;
            }
        }
    }
    recursionStack[node] = false;
    return false;
}

bool detect_deadlock()
{
    bool visited[totalProcesses] = {false};
    bool recursionStack[totalProcesses] = {false};

    for (int i = 0; i < totalProcesses; i++)
    {
        if (dfs_cycle_detection(i, visited, recursionStack))
        {
            return true;
        }
    }
    return false;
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
    printf("Initializing scenario...\n\n");

    initialize_deadlock_scenario();
    print_process_states();

    build_wait_for_graph();
    visualize_resource_allocation_graph();

    if (detect_deadlock())
    {
        printf("Deadlock detected: Circular wait condition found.\n");
    }
    else
    {
        printf("No deadlock detected.\n");
    }

    return 0;
}
