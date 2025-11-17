#include<stdio.h>
#include <pthread.h>
pthread_rwlock_t rwlock;
int a=10;
void *fun1(void *arg)
{
    pthread_rwlock_rdlock(&rwlock);
    printf("%d",a);
    pthread_rwlock_unlock(&rwlock);
}
void *fun2(void *arg)
{
    pthread_rwlock_rdlock(&rwlock);
    printf("%d",a);
    pthread_rwlock_unlock(&rwlock);
}
void *fun3(void *arg)
{
    pthread_rwlock_rdlock(&rwlock);
    printf("%d",a);
    pthread_rwlock_unlock(&rwlock);
}
void *fun4(void *arg)
{
    pthread_rwlock_wrlock(&rwlock);
    ++a;
    pthread_rwlock_unlock(&rwlock);
}
void *fun5(void *arg)
{
    pthread_rwlock_wrlock(&rwlock);
    ++a;
    pthread_rwlock_unlock(&rwlock);
}
int main()
{
    pthread_rwlock_init(&rwlock,NULL);
    pthread_t th1,th2,th3,th4,th5;
    pthread_create(&th1,NULL,fun1,NULL);
    pthread_create(&th2,NULL,fun2,NULL);
    pthread_create(&th3,NULL,fun3,NULL);
    pthread_create(&th4,NULL,fun4,NULL);
    pthread_create(&th5,NULL,fun5,NULL); 
    pthread_join(th1,NULL);   
    pthread_join(th2,NULL); 
    pthread_join(th3,NULL); 
    pthread_join(th4,NULL); 
    pthread_join(th5,NULL); 
}