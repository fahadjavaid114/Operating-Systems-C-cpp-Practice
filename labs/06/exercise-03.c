#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
int main()
{
pid_t pid;
int fib_terms, fact_number, first, second, next, fact_result = 1;
printf("Enter the number of Fibonacci numbers to print: ");
scanf("%d", &fib_terms);
printf("Enter the number for calculating factorial: ");
scanf("%d", &fact_number);
pid = fork();
if (pid < 0)
{
perror("Fork failed");
return 1;
}
if (pid == 0)
{
first = 0;
second = 1;
if (fib_terms >= 1)
{
printf("Fibonacci series: %d ", first);
}
if (fib_terms >= 2)
{
printf("%d ", second);
}
for (int i = 3; i <= fib_terms; i++)
{
next = first + second;
printf("%d ", next);
first = second;
second = next;
}
printf("\n");
return 0;
}
pid = fork();
if (pid < 0)
{
perror("Fork failed");
return 1;
}
if (pid == 0)
{
for (int i = 1; i <= fact_number; i++)
{
fact_result *= i;
}
printf("Factorial of %d is %d\n", fact_number, fact_result);
return 0;
}
wait(NULL);
wait(NULL);
printf("Both child processes successfully executed.\n");
return 0;
}
