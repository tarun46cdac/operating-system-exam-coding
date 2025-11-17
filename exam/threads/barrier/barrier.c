#include<stdio.h>
#include <pthread.h>
#include<unistd.h>
pthread_barrier_t barrier;
void    *lcd(void   *arg)
{
    printf("lcd installing\n");
    sleep(6);
    printf("lcd installed\n");
    pthread_barrier_wait(&barrier);
    printf("lcd strated\n");
    pthread_exit(NULL);
}
void    *uart(void   *arg)
{
    printf("uart installing\n");
    sleep(8);
    printf("uart installed\n");
    pthread_barrier_wait(&barrier);
    printf("uart strated\n");
    pthread_exit(NULL);
}
void    *spi(void   *arg)
{
    printf("spi installing\n");
    sleep(7);
    printf("spi installed\n");
    pthread_barrier_wait(&barrier);
    printf("spi strated\n");
    pthread_exit(NULL);
}
void    *sensor(void   *arg)
{
    printf("sensor installing\n");
    sleep(4);
    printf("sensor installed\n");
    pthread_barrier_wait(&barrier);
    printf("sensor strated\n");
    pthread_exit(NULL);
}
int main()
{
    pthread_barrier_init(&barrier,NULL, 4);
    pthread_t th1,th2,th3,th4;
    pthread_create(&th1,NULL,lcd,NULL);
    pthread_create(&th2,NULL,uart,NULL);
    pthread_create(&th3,NULL,spi,NULL);
    pthread_create(&th4,NULL,sensor,NULL);
    pthread_join(th1,NULL);
    pthread_join(th2,NULL);
    pthread_join(th3,NULL);
    pthread_join(th4,NULL);
    return 0;
}