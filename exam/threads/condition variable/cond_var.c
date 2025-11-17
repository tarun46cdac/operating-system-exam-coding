#include<stdio.h>
 #include <pthread.h>
 pthread_mutex_t lock;
 pthread_cond_t cond;
 int ready;
int a;
int b[2];
void *fun1(void *)
{
    
    pthread_mutex_lock(&lock);
    b[0]=10;
    ready=1;
    pthread_cond_wait(&cond,&lock);
    printf("\n%d  %d\n",b[0],b[1]);
    pthread_mutex_unlock(&lock);
}
void *fun2(void *)
{
    while(!ready)
    {}
    pthread_mutex_lock(&lock);
    b[1]=20;
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&lock);
}
int main()
{
    pthread_cond_init(&cond,NULL);

    pthread_mutex_init(&lock,NULL);
    pthread_t th1,th2;
    pthread_create(&th1,NULL,fun1,NULL);
    pthread_create(&th2,NULL,fun2,NULL);
    pthread_join(th1, NULL);
    pthread_join(th2, NULL);    
    pthread_mutex_destroy(&lock);    
        
}