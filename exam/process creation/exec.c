#include<stdio.h>
#include <unistd.h>
int main()
{
    int ret;
    ret=execlp("gcc","gcc","fork.c",NULL);
    if(-1==ret)
    {
        perror("exec fail");
    }
}