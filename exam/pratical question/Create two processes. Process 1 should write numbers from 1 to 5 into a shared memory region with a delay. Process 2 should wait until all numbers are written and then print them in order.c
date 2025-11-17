// Create two processes.
// Process 1 should write numbers from 1 to 5 into a shared memory region with a delay.
// Process 2 should wait until all numbers are written and then print them in order.
#include <stdio.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <semaphore.h>
#include<unistd.h>
sem_t *sem;
int main()
{
    int fd;
    fd = shm_open("memory", O_CREAT | O_RDWR, 0666);
    ftruncate(fd, 1024);
    int *buf;
    buf = mmap(NULL, 1024, PROT_WRITE | PROT_READ, MAP_SHARED, fd, 0);
    sem = sem_open("my sem", O_CREAT);
    pid_t pid;
    pid = fork();
    if (pid == 0)
    {
        sem = sem_open("my sem", O_CREAT, 0666, 0);
        for (int i = 0; i < 5; i++)
        {
            buf[i] = i + 1;
            sleep(1);
        }
        sem_post(sem);
    }
    else
    {
        sem = sem_open("my sem", O_CREAT);
        sem_wait(sem);
        for (int i = 0; i < 5; i++) 
        {
             printf("%d ", buf[i]);
        }


    }
    return 0;
}  //wait(NULL);instead of semafore waste of time