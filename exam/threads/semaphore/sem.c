#include<stdio.h>
#include <semaphore.h>
#include<pthread.h>
#include<unistd.h>
int a;
sem_t sem,sem1;
void *funinc(void *arg)
{
    while(1)
    {
        sem_wait(&sem);
        ++a;
        printf("inc:%d\n",a);
        sem_post(&sem1);
    }   
       
        return NULL;
    
}
void *fundec(void *arg)
{
        while(1)
        {
            sem_wait(&sem1);
            --a;
            printf("dec:%d\n",a);
            sem_post(&sem);
        }
      
        return NULL;
    
}
int main()
{
    pthread_t th1,th2;
    sem_init(&sem,0, 1);
    sem_init(&sem1,0, 0);
    pthread_create(&th1,NULL,funinc,NULL);
    pthread_create(&th2,NULL,fundec,NULL);
    pthread_join(th1,NULL);
    pthread_join(th2,NULL);
    sem_destroy(&sem);
    sem_destroy(&sem1);

    return 0;
}