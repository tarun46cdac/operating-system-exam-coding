#include <stdio.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <mqueue.h>
#include<unistd.h>
int main()
{
    struct mq_attr attr = {0, 10, 1024, 0};
    mqd_t mq;
    mq= mq_open("/message",O_CREAT| O_RDONLY);
    char buffer[1024];
    while(1)
    {
    mq_receive(mq,buffer,sizeof(buffer),0);
    printf("%s",buffer);
    sleep(1);
    }
    mq_close(mq);
}