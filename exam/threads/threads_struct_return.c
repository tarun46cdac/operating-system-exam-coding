#include<stdio.h>
#include <pthread.h>
#include<string.h>
struct emp 
{
    int id;
    char name[10];
    int sal;
};
struct emp a;
void *printfun (void *arg)
{
    a = *(struct emp*)arg;
    printf("%d  %s  %d\n",a.id,a.name,a.sal);
    pthread_exit(&a.sal);

}

int main()
{
    struct emp e;
    e.id=1;
    strcpy(e.name,"tarun");
    e.sal=5000;
    pthread_t th1;
    pthread_create(&th1,NULL,printfun,&e);
    int *z;
    pthread_join(th1, (void **)&z);
    printf("%d",*z);
}