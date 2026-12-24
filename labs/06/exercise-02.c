#include<stdio.h>
#include<unistd.h>
#include<sys/wait.h>
int main()
{
pid_t pid;
int N, first, second, next;
printf("Enter the number of Fibonacci numbers to print: ");
scanf("%d", &N);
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
if (N >= 1)
{
printf("%d ", first);
}
if (N >= 2)
{
printf("%d ", second);
}
for (int i = 3; i <= N; i++)
{
next = first + second;
printf("%d ", next);
first = second;
second = next;
}
printf("\n");
return 0;
}
wait(NULL);
printf("Parent process: Child has finished execution.\n");
return 0;
}
