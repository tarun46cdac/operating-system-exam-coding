//Create a program where a parent sends a string to the child process through a pipe, and the child prints the string reversed.
#include<stdio.h> 
#include <unistd.h>
int fd[2];
int main()
{
    pid_t pid;
    pipe(fd);
    pid=fork();
    
    if(pid==0)
    {
        close(fd[1]);
        char buf[10];
        ssize_t data;
        data= read( fd[0],buf, sizeof(buf));
        close(fd[0]);
       for(int i = data - 1; i >= 0; i--)
            printf("%c", buf[i]);
        printf("\n");

    }
    else
    {
  
        close(fd[0]);
        write(fd[1],"hello\0",6);
        close(fd[1]);
    }
}