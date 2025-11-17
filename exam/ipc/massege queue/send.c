#include <stdio.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <mqueue.h>
#include<unistd.h>
int main()
{
    struct mq_attr attr = {0, 10, 1024, 0};
    mqd_t mq;
    mq= mq_open("/message",O_CREAT| O_WRONLY,0666,&attr);
    while(1)
    {
    mq_send(mq,"hello\n",6,0);
    }
    mq_close(mq);

}