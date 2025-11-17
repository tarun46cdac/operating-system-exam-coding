#include <stdio.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
 #include <unistd.h>
 #include <semaphore.h>
int main()
{
    int fd;
    fd=shm_open("memory",O_CREAT|O_RDWR,0666);
    ftruncate(fd,1024);
    char *buf;
    buf=mmap(NULL,1024, PROT_READ|PROT_WRITE, MAP_SHARED,fd,0);

     sem_t *sem=sem_open("my sem",O_CREAT,0666,1);
    sem_wait(sem);
    stpcpy(buf,"hello");
    sem_post(sem);
    
}