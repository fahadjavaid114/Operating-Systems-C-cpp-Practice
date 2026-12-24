#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct
{
    int N;
    long long result;
} ThreadParams;

void* calculateEvenSum(void* arg)
{
    ThreadParams* params = (ThreadParams*)arg;
    long long sum = 0;
    
    for (int i = 2; i <= params->N; i += 2)
    {
        sum += i;
    }
    
    params->result = sum;
    return NULL;
}

void* calculateOddSum(void* arg)
{
    ThreadParams* params = (ThreadParams*)arg;
    long long sum = 0;
    
    for (int i = 1; i <= params->N; i += 2)
    {
        sum += i;
    }
    
    params->result = sum;
    return NULL;
}

void* calculateFactorial(void* arg)
{
    ThreadParams* params = (ThreadParams*)arg;
    long long factorial = 1;
    
    for (int i = 1; i <= params->N; ++i)
    {
        factorial *= i;
    }
    
    params->result = factorial;
    return NULL;
}

int main()
{
    int N;
    printf("Enter a number: ");
    scanf("%d", &N);

    if (N > 20)
    {
        printf("Warning: Large N may cause integer overflow!\n");
        N = 20;
    }
    pthread_t evenThread, oddThread, factorialThread;

    ThreadParams evenParams = {N, 0};
    ThreadParams oddParams = {N, 0};
    ThreadParams factorialParams = {N, 0};

    int evenCreate = pthread_create(&evenThread, NULL, calculateEvenSum, &evenParams);
    int oddCreate = pthread_create(&oddThread, NULL, calculateOddSum, &oddParams);
    int factorialCreate = pthread_create(&factorialThread, NULL, calculateFactorial, &factorialParams);

    if (evenCreate != 0 || oddCreate != 0 || factorialCreate != 0)
    {
        fprintf(stderr, "Error creating threads\n");
        return 1;
    }

    pthread_join(evenThread, NULL);
    pthread_join(oddThread, NULL);
    pthread_join(factorialThread, NULL);

    printf("\nComputation Results:\n");
    printf("Sum of Even Numbers: %lld\n", evenParams.result);
    printf("Sum of Odd Numbers: %lld\n", oddParams.result);
    printf("Factorial: %lld\n", factorialParams.result);

    return 0;
}
