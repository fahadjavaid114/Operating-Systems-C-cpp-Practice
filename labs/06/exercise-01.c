#include<stdio.h>
#include<unistd.h>
#include<sys/wait.h>
int main()
{
pid_t pid1, pid2;
int num1, num2;
int sum, product;
printf("Enter two numbers: ");
scanf("%d %d", &num1, &num2);
pid1 = fork();
if (pid1 < 0)
{
perror("Fork failed for P1");
return 1;
}
if (pid1 == 0)
{
sum = num1 + num2;
printf("P1: Sum of %d and %d is %d\n", num1, num2, sum);
return 0;
}
pid2 = fork();
if (pid2 < 0)
{
perror("Fork failed for P2");
return 1;
}
if (pid2 == 0)
{
product = num1 * num2;
printf("P2: Product of %d and %d is %d\n", num1, num2, product);
return 0;
}
wait(NULL);
wait(NULL);
printf("Both child processes have executed successfully\n");
}
