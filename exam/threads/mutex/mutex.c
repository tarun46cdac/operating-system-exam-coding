#include<stdio.h>
#include <pthread.h>
#include<unistd.h>
int a;
pthread_mutex_t lock;
int i,j;
void *funinc(void *arg)
{
        if(i>=5)
        {
            return NULL;
        }
       
        pthread_mutex_lock(&lock);
        ++a;
         i++;
        printf("inc:%d\n",a);
        funinc(NULL);
        pthread_mutex_unlock(&lock);
        return NULL;
    
}
void *fundec(void *arg)
{
    if(j>=5)
    {
        return NULL;
    }
        pthread_mutex_lock(&lock);
        --a;
        j++;
        printf("dec:%d\n",a);
        fundec(NULL);
        pthread_mutex_unlock(&lock);
        return NULL;
    
}
int main()
{
    pthread_t th1,th2;
    pthread_mutexattr_t rattr;
    pthread_mutexattr_init(&rattr);
    pthread_mutexattr_settype(&rattr, PTHREAD_MUTEX_RECURSIVE);

    pthread_mutex_init(&lock,&rattr);
    pthread_create(&th1,NULL,funinc,NULL);
    pthread_create(&th2,NULL,fundec,NULL);
    pthread_join(th1,NULL);
    pthread_join(th2,NULL);
    pthread_mutex_destroy(&lock);
    return 0;
}