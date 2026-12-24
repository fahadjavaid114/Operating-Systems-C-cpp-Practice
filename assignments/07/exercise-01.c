#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define maxP 10
#define maxR 10

int P, R;
int Allocation[maxP][maxR], Max[maxP][maxR], Available[maxR];
int Need[maxP][maxR];

void calculateNeed()
{
    for (int i = 0; i < P; i++)
        for (int j = 0; j < R; j++)
            Need[i][j] = Max[i][j] - Allocation[i][j];
}

bool isSafe(int *safeSeq)
{
    int Work[maxR];
    bool Finish[maxP] = {false};
    memcpy(Work, Available, sizeof(Work));

    int count = 0;

    printf("\nSafety Algorithm Trace");
    while (count < P)
    {
        bool found = false;
        for (int i = 0; i < P; i++)
        {
            if (!Finish[i])
            {
                bool possible = true;
                for (int j = 0; j < R; j++)
                {
                    if (Need[i][j] > Work[j])
                    {
                        possible = false;
                        break;
                    }
                }

                if (possible)
                {
                    for (int k = 0; k < R; k++)
                        Work[k] += Allocation[i][k];

                    Finish[i] = true;
                    safeSeq[count++] = i;
                    found = true;

                    printf("Process P%d can finish, Work: [", i);
                    for (int w = 0; w < R; w++)
                        printf("%d%s", Work[w], (w == R - 1 ? "]\n" : ", "));
                }
            }
        }

        if (!found)
        {
            printf("No further process can safely execute.\n");
            return false;
        }
    }

    return true;
}

bool requestResources(int pid, int Request[])
{
    printf("\nProcessing Request from P%d", pid);
    printf("Request: ");
    for (int i = 0; i < R; i++)
        printf("%d ", Request[i]);
    printf("\n");

    for (int i = 0; i < R; i++)
    {
        if (Request[i] > Need[pid][i])
        {
            printf("Error: Request exceeds Need.\n");
            return false;
        }
    }

    for (int i = 0; i < R; i++)
    {
        if (Request[i] > Available[i])
        {
            printf("Error: Request exceeds Available resources.\n");
            return false;
        }
    }

    for (int i = 0; i < R; i++)
    {
        Available[i] -= Request[i];
        Allocation[pid][i] += Request[i];
        Need[pid][i] -= Request[i];
    }

    int safeSeq[maxP];
    if (isSafe(safeSeq))
    {
        printf("Request can be safely granted.\n");
        printf("Safe Sequence: ");
        for (int i = 0; i < P; i++)
            printf("P%d%s", safeSeq[i], (i == P - 1 ? "\n" : " -> "));
        return true;
    }
    else
    {
        for (int i = 0; i < R; i++)
        {
            Available[i] += Request[i];
            Allocation[pid][i] -= Request[i];
            Need[pid][i] += Request[i];
        }
        printf("Request would lead to unsafe state. Rolled back.\n");
        return false;
    }
}

void displayState()
{
    printf("\nCurrent System State:");
    printf("Process\tAllocation\tMax\t\tNeed\n");
    for (int i = 0; i < P; i++)
    {
        printf("P%d\t", i);
        for (int j = 0; j < R; j++)
            printf("%d ", Allocation[i][j]);
        printf("\t\t");
        for (int j = 0; j < R; j++)
            printf("%d ", Max[i][j]);
        printf("\t\t");
        for (int j = 0; j < R; j++)
            printf("%d ", Need[i][j]);
        printf("\n");
    }

    printf("Available: ");
    for (int i = 0; i < R; i++)
        printf("%d ", Available[i]);
    printf("\n");
}

int main()
{
    printf("Enter number of processes (P): ");
    scanf("%d", &P);
    printf("Enter number of resource types (R): ");
    scanf("%d", &R);

    printf("Enter Allocation Matrix:\n");
    for (int i = 0; i < P; i++)
        for (int j = 0; j < R; j++)
            scanf("%d", &Allocation[i][j]);

    printf("Enter Maximum Matrix:\n");
    for (int i = 0; i < P; i++)
        for (int j = 0; j < R; j++)
            scanf("%d", &Max[i][j]);

    printf("Enter Available Resources:\n");
    for (int i = 0; i < R; i++)
        scanf("%d", &Available[i]);

    calculateNeed();

    int safeSeq[maxP];
    if (isSafe(safeSeq))
    {
        printf("\nInitial state is SAFE.\nSafe Sequence: ");
        for (int i = 0; i < P; i++)
            printf("P%d%s", safeSeq[i], (i == P - 1 ? "\n" : " -> "));
    }
    else
    {
        printf("\nInitial state is UNSAFE.\n");
    }
    int choice;
    do
    {
        displayState();
        printf("\nMenu:\n");
        printf("1. Make a resource request\n");
        printf("2. Run safety check\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            int pid, req[maxR];
            printf("Enter process number (0 to %d): ", P - 1);
            scanf("%d", &pid);
            if (pid < 0 || pid >= P)
            {
                printf("Invalid process number.\n");
                continue;
            }

            printf("Enter resource request: ");
            for (int i = 0; i < R; i++)
                scanf("%d", &req[i]);

            requestResources(pid, req);
        }
        else if (choice == 2)
        {
            int safeSeqCheck[maxP];
            if (isSafe(safeSeqCheck))
            {
                printf("System is in a SAFE state.\nSafe Sequence: ");
                for (int i = 0; i < P; i++)
                    printf("P%d%s", safeSeqCheck[i], (i == P - 1 ? "\n" : " -> "));
            }
            else
            {
                printf("System is in an UNSAFE state.\n");
            }
        }
    } while (choice != 3);

    return 0;
}
