#include <stdio.h>
#include <stdbool.h>

#define MAX_FRAMES 10
#define MAX_PAGES 20

int frames[MAX_FRAMES];
int pages[MAX_PAGES];
int frame_count, page_count;

void initialize()
{
    printf("Enter number of frames: ");
    scanf("%d", &frame_count);

    printf("Enter number of pages: ");
    scanf("%d", &page_count);

    printf("Enter page reference string: ");
    for (int i = 0; i < page_count; i++)
    {
        scanf("%d", &pages[i]);
    }
}

void reset_frames()
{
    for (int i = 0; i < frame_count; i++)
        frames[i] = -1;
}

void print_frames()
{
    for (int i = 0; i < frame_count; i++)
    {
        if (frames[i] == -1)
            printf(" - ");
        else
            printf("%2d ", frames[i]);
    }
    printf("\n");
}

void fifo()
{
    reset_frames();
    int front = 0, page_faults = 0;

    printf("\nFIFO Page Replacement:\n");

    for (int i = 0; i < page_count; i++)
    {
        bool found = false;

        for (int j = 0; j < frame_count; j++)
        {
            if (frames[j] == pages[i])
            {
                found = true;
                break;
            }
        }

        if (!found)
        {
            frames[front] = pages[i];
            front = (front + 1) % frame_count;
            page_faults++;
        }

        printf("Page %2d -> ", pages[i]);
        print_frames();
    }

    printf("Total Page Faults (FIFO): %d\n", page_faults);
}

void lru()
{
    reset_frames();
    int recent[MAX_FRAMES] = {0};
    int time = 0, page_faults = 0;

    printf("\nLRU Page Replacement:\n");

    for (int i = 0; i < page_count; i++)
    {
        time++;
        bool found = false;
        int index = -1;

        for (int j = 0; j < frame_count; j++)
        {
            if (frames[j] == pages[i])
            {
                found = true;
                index = j;
                break;
            }
        }

        if (found)
        {
            recent[index] = time;
        }
        else
        {
            int lru = 0;
            for (int j = 1; j < frame_count; j++)
            {
                if (recent[j] < recent[lru])
                    lru = j;
            }

            frames[lru] = pages[i];
            recent[lru] = time;
            page_faults++;
        }
        printf("Page %2d -> ", pages[i]);
        print_frames();
    }
    printf("Total Page Faults (LRU): %d\n", page_faults);
}

void optimal()
{
    reset_frames();
    int page_faults = 0;

    printf("\nOptimal Page Replacement:\n");

    for (int i = 0; i < page_count; i++)
    {
        bool found = false;

        for (int j = 0; j < frame_count; j++)
        {
            if (frames[j] == pages[i])
            {
                found = true;
                break;
            }
        }
        if (!found)
        {
            int farthest = i + 1;
            int index = -1;

            for (int j = 0; j < frame_count; j++)
            {
                int k;
                for (k = i + 1; k < page_count; k++)
                {
                    if (frames[j] == pages[k])
                        break;
                }
                if (k > farthest)
                {
                    farthest = k;
                    index = j;
                }
                if (k == page_count)
                {
                    index = j;
                    break;
                }
            }
            if (index == -1)
                index = 0;

            frames[index] = pages[i];
            page_faults++;
        }
        printf("Page %2d -> ", pages[i]);
        print_frames();
    }
    printf("Total Page Faults (Optimal): %d\n", page_faults);
}


int main()
{
    initialize();

    fifo();
    lru();
    optimal();

    return 0;
}
