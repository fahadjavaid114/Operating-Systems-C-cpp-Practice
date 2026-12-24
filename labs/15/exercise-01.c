#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_BLOCKS 10
#define MAX_PROCESSES 10

typedef struct 
{
    int size;
    bool is_allocated;
} MemoryBlock;

typedef struct 
{
    int required_size;
} Process;

MemoryBlock memory_blocks[MAX_BLOCKS];
Process processes[MAX_PROCESSES];
int block_count = 0;
int process_count = 0;

void initialize_memory() 
{
    printf("Enter the number of memory blocks= ");
    scanf("%d", &block_count);
    
    for (int i = 0; i < block_count; i++) 
    {
        printf("Enter the size of memory block %d= ", i + 1);
        scanf("%d", &memory_blocks[i].size);
        memory_blocks[i].is_allocated = false;
    }
}

void initialize_processes() 
{
    printf("Enter the number of processes= ");
    scanf("%d", &process_count);
    
    for (int i = 0; i < process_count; i++) 
    {
        printf("Enter the required size of process p%d= ", i + 1);
        scanf("%d", &processes[i].required_size);
    }
}

void reset_memory_allocation() 
{
    for (int i = 0; i < block_count; i++) 
    {
        memory_blocks[i].is_allocated = false;
    }
}

void first_fit_allocation() 
{
    printf("\nFirst Fit Allocation=\n");
    reset_memory_allocation();
    
    for (int i = 0; i < process_count; i++) 
    {
        bool allocated = false;
        
        for (int j = 0; j < block_count; j++) 
        {
            if (!memory_blocks[j].is_allocated && memory_blocks[j].size >= processes[i].required_size) 
            {
                memory_blocks[j].is_allocated = true;
                printf("p%d allocated at block %d\n", i + 1, j + 1);
                allocated = true;
                break;
            }
        }
        
        if (!allocated) 
        {
            printf("Failed to allocate p%d\n", i + 1);
        }
    }
}

void best_fit_allocation() 
{
    printf("\nBest Fit Allocation=\n");
    reset_memory_allocation();
    
    for (int i = 0; i < process_count; i++) 
    {
        int best_index = -1;
        int best_size = INT_MAX;
        
        for (int j = 0; j < block_count; j++) 
        {
            if (!memory_blocks[j].is_allocated && 
                memory_blocks[j].size >= processes[i].required_size && 
                memory_blocks[j].size < best_size) 
            {
                best_size = memory_blocks[j].size;
                best_index = j;
            }
        }
        
        if (best_index != -1) 
        {
            memory_blocks[best_index].is_allocated = true;
            printf("p%d allocated at block %d\n", i + 1, best_index + 1);
        } 
        else 
        {
            printf("Failed to allocate p%d\n", i + 1);
        }
    }
}

void worst_fit_allocation() 
{
    printf("\nWorst Fit Allocation=\n");
    reset_memory_allocation();
    
    for (int i = 0; i < process_count; i++) 
    {
        int worst_index = -1;
        int worst_size = -1;
        
        for (int j = 0; j < block_count; j++) 
        {
            if (!memory_blocks[j].is_allocated && 
                memory_blocks[j].size >= processes[i].required_size && 
                memory_blocks[j].size > worst_size) 
            {
                worst_size = memory_blocks[j].size;
                worst_index = j;
            }
        }
        
        if (worst_index != -1) 
        {
            memory_blocks[worst_index].is_allocated = true;
            printf("p%d allocated at block %d\n", i + 1, worst_index + 1);
        } 
        else 
        {
            printf("Failed to allocate p%d\n", i + 1);
        }
    }
}

int main() 
{
    initialize_memory();
    initialize_processes();
    
    first_fit_allocation();
    best_fit_allocation();
    worst_fit_allocation();
    
    return 0;
}
