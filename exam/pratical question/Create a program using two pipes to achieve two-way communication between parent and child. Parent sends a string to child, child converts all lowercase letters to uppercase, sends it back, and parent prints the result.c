//Create a program using two pipes to achieve two-way communication between parent and child.
//Parent sends a string to child, child converts all lowercase letters to uppercase, sends it back, and parent prints the result.
#include<stdio.h>
#include<unistd.h>
#include<string.h>
int main()
{
    int fd1[2];
    int fd2[2];
    pipe(fd1);
    pipe(fd2);
    pid_t pid;
    pid=fork();
    if(pid==0)
    {
        close(fd1[1]);
        char buf[10];
        read(fd1[0],buf,sizeof(buf));
        close(fd1[0]);

        for(int i=0;buf[i]!='\0';i++)
        {
            buf[i]=buf[i]-32;
        }
        //printf("%s",buf);
        
        close(fd2[0]);
        write(fd2[1],buf,strlen(buf)+1);
        close(fd2[1]);
    }

    else
    {
        close(fd1[0]);
        write(fd1[1],"tarun\0",6);
        close(fd1[1]);
        wait(NULL);
        close(fd2[1]);
        char buf1[10];
        read(fd2[0],buf1,sizeof(buf1));
        close(fd2[0]);
         printf("%s",buf1);
    }
}