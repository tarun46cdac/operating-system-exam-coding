#include<stdio.h>
#include<pthread.h>
#include <semaphore.h>
#include<unistd.h>
int a;
sem_t sem,sem_signal;
void *odd(void *arg)
{
    
    while(a<=20)
    {
        sem_wait(&sem_signal);
        a++;
        if(a%2==1&&a<=20)
        {
            printf("odd:%d\n",a);
        }
        sem_post(&sem);
    }
}
void *even(void *arg)
{
    
    while(a<=20)
    {
        sem_wait(&sem);
        a++;
        if(a%2==0&&a<=20)
        {
            printf("even:%d\n",a);
        }
        sem_post(&sem_signal);   
    }

}
int main()
{
    sem_init(&sem,0, 0);
    sem_init(&sem_signal, 0, 1);
    pthread_t th1,th2;
    pthread_create(&th1,NULL,odd,NULL);
    pthread_create(&th2,NULL,even,NULL);
    pthread_join(th1,NULL);
    pthread_join(th2,NULL);

}