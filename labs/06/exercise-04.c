#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
int main()
{
pid_t pid;
pid = fork();
if (pid < 0)
{
perror("Fork failed");
return 1;
}   
if (pid == 0)
{
printf("SpongeBob: Making food...\n");
sleep(2);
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
printf("Squidward: Taking payments...\n");
sleep(3);
return 0;
}
wait(NULL);
wait(NULL);
printf("Mr. Krabs: Time to count me money!\n");
return 0;
}
