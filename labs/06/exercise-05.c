#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
int main()
{
pid_t pid;
int i;
for (i = 0; i < 5; i++)
{
pid = fork();
if (pid < 0)
{
perror("Fork failed");
return 1;
}
if (pid == 0)
{
printf("SpongeBob: Flipping patty %d...\n", i + 1);
sleep(1);
printf("Patty %d flipped!\n", i + 1);
return 0;
}
}
for (i = 0; i < 3; i++)
{
pid = fork();
if (pid < 0)
{
perror("Fork failed");
return 1;
}
if (pid == 0)
{
printf("SpongeBob: Taking order %d...\n", i + 1);
sleep(2);
printf("Order %d taken!\n", i + 1);
return 0;
}
}
for (i = 0; i < 8; i++)
{
wait(NULL);
}
printf("SpongeBob: Cleaning the kitchen...\n");
sleep(1);
printf("Kitchen cleaned!\n");
return 0;
}
