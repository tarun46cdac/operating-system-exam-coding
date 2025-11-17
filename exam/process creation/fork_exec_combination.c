#include<stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include<string.h>
int main()
{
    pid_t pid,pid1,pid2;
    pid=fork();
    if(-1==pid)
    {
        perror("fork fail");
    }
        else if(0==pid)
    {
        char *buffer="#include<stdio.h>\n"
                      "int main()\n"
                      "{\n"
                      "printf(\"hello world\");"
                      "}\n";
        int fd;
        fd=open("hello.c", O_CREAT|O_RDWR,S_IRWXU);
        write(fd,buffer, strlen(buffer));
        close(fd);
        return 0;
        
    }

    wait(NULL);

    pid1=fork();
    if(-1==pid1)
    {
        perror("fork fail");
    }
    else if(0==pid1)
    {
        execlp("gcc","gcc","hello.c", NULL );
        return 0;
    }

    wait(NULL);

    pid2=fork();
    if(-1==pid2)
    {
        perror("fork fail");
    }
    else if(0==pid2)
    {
        execlp("./a.out","./a.out", NULL );
        return 0;
    }
    wait(NULL);
}