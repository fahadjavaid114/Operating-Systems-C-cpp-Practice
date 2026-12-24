#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define maxR 100
#define maxF 10

int find_lru(int time[], int n)
{
    int min = time[0], pos = 0;
    for (int i = 1; i < n; i++)
    {
        if (time[i] < min)
        {
            min = time[i];
            pos = i;
        }
    }
    return pos;
}

void simulate_lru(int frames_count, int reference_string[], int ref_len)
{
    int frames[maxF];
    int time[maxF];
    int count = 0, faults = 0, timer = 0;
    bool found;

    for (int i = 0; i < frames_count; i++)
    {
        frames[i] = -1;
    }
    printf("LRU Page Replacement Simulation:\n");

    for (int i = 0; i < ref_len; i++)
    {
        found = false;
        for (int j = 0; j < frames_count; j++)
        {
            if (frames[j] == reference_string[i])
            {
                timer++;
                time[j] = timer;
                found = true;
                break;
            }
        }
        if (!found)
        {
            int pos;
            if (count < frames_count)
            {
                pos = count;
                count++;
            }
            else
            {
                pos = find_lru(time, frames_count);
            }
            frames[pos] = reference_string[i];
            timer++;
            time[pos] = timer;
            faults++;
        }
        printf("After accessing %2d: [", reference_string[i]);
        for (int k = 0; k < frames_count; k++)
        {
            if (frames[k] != -1)
                printf(" %2d", frames[k]);
            else
                printf(" --");
        }
        printf(" ]\n");
    }
    printf("\nTotal Page Faults: %d\n", faults);
}




int main()
{
    int frames_count;
    int reference_string[maxR];
    int ref_len;

    printf("Enter no of page frames: ");
    scanf("%d", &frames_count);

    printf("Enter no of page references: ");
    scanf("%d", &ref_len);

    printf("Enter page reference string:\n");
    for (int i = 0; i < ref_len; i++)
        scanf("%d", &reference_string[i]);

    simulate_lru(frames_count, reference_string, ref_len);

    if (ref_len >= 6)
    {
        printf("\nModifying reference string...\n");
        reference_string[4] = 5; 
        reference_string[5] = 6; 
        simulate_lru(frames_count, reference_string, ref_len);
    }
    else
    {
        printf("Need at least 6 references\n");
    }

    return 0;
}
