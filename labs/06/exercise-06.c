#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
int is_prime(int num)
{
if (num <= 1)
{
return 0;
}
for (int i = 2; i * i <= num; i++)
{
if (num % i == 0)
{
return 0;
}
}
return 1;
}
int main()
{
pid_t pid1, pid2;
int N, prime_count = 0;
printf("Enter a number N: ");
scanf("%d", &N);
pid1 = fork();
if (pid1 < 0)
{
perror("Fork failed");
return 1;
}
if (pid1 == 0)
{
printf("Child 1: Prime numbers up to %d are: ", N);
for (int i = 2; i <= N; i++)
{
if (is_prime(i))
{
printf("%d ", i);
}
}
printf("\n");
return 0;
}
pid2 = fork();
if (pid2 < 0)
{
perror("Fork failed");
return 1;
}
if (pid2 == 0)
{
for (int i = 2; i <= N; i++)
{
if (is_prime(i))
{
prime_count++;
}
}
printf("Child 2: Total number of primes up to %d is: %d\n", N, prime_count);
return 0;
}
waitpid(pid1, NULL, 0);
waitpid(pid2, NULL, 0);
printf("Parent: Both child processes have finished.\n");
return 0;
}
