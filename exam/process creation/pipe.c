#include<stdio.h>
#include <unistd.h>
#include <unistd.h>
int main()
{
    int pipefd[2];
    pipe(pipefd);
    pid_t pid;
    pid=fork();
    if(pid==-1)
    {
        perror("error fork");
    }
    else if(pid==0)
    {
        close(pipefd[0]);
        write(pipefd[1],"hello\0",6);
        close(pipefd[1]);
    }
    else
    {
        close(pipefd[1]);
        char buffer[10];
        read(pipefd[0],buffer,sizeof(buffer));
        close(pipefd[1]);
        printf("%s",buffer);
        wait(NULL);
    }
}