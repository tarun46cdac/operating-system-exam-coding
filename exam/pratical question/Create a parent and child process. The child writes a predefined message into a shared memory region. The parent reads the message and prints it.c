//Create a parent and child process.
//The child writes a predefined message into a shared memory region.
//The parent reads the message and prints it.
#include<stdio.h>
#include <sys/mman.h>
#include <sys/stat.h>      
#include <fcntl.h>         

int main()
{
    int fd;
    fd=shm_open("memory",  O_CREAT|O_RDWR, 0666);
    ftruncate(fd, 1024);
    char *buf;
    buf=mmap(NULL,1024,PROT_WRITE|PROT_READ,MAP_SHARED,fd,0);
    pid_t pid;
    pid=fork();
    if(pid==0)
    {
        sprintf(buf,"%s","hello\n");
    }
    else
    {
        printf("%s",buf);
    }
    return 0;
}