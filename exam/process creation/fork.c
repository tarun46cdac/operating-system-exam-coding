#include<stdio.h>
#include <unistd.h>
#include <sys/wait.h>
int main()
{
	printf("in main parent\n");
	pid_t pid;
	pid=fork();
	if (-1==pid)
	{
		perror("fork failed\n");
	}
	else if(0==pid)
	{
		printf("in child\n");
		printf("pid:%d\n",getpid());
		printf("ppid:%d\n",getppid());
	}
	else 
	{
		wait(NULL);
		printf("in parnet\n");
		printf("pid:%d\n",getpid());
		printf("ppid:%d\n",getppid());
	}
}
