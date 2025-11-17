#include<stdio.h>
#include<string.h>
#include<pthread.h>
#include <stdlib.h>
struct emp
{
    int id;
    char name[10];
    int sal;
};
void *funprint(void *arg)
{
    struct emp *a;
    a=(struct emp*)arg;
    printf("%d  %s  %d\n",a->id,a->name,a->sal);
    pthread_exit(&a->sal);
}
int main()
{
    pthread_attr_t attr;

    pthread_attr_init(&attr);
    int *b=malloc(1024*1024);
    pthread_attr_setstack(&attr,b,1024*1024);
    pthread_attr_setschedpolicy(&attr,SCHED_RR);
    pthread_attr_setdetachstate(&attr,PTHREAD_CREATE_JOINABLE);
    
    struct sched_param param1;
    param1.sched_priority=50;
    pthread_attr_setschedparam(&attr,&param1);

    struct emp e;
    e.id=1;
    strcpy(e.name,"tarun");
    e.sal=5000;
    pthread_t th1;
    pthread_create(&th1,NULL,funprint,&e);
    int *a;
    pthread_join(th1,(void**)&a);
    printf("%d\n",*a);
    pthread_attr_destroy(&attr);
}