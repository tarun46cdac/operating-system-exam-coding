#include<stdio.h>
#include <fcntl.h>
#include <unistd.h>
int main()
{
    int fd;
    fd=open("file1.txt", O_CREAT | O_RDWR, 0666);
    write(fd,"hello world", 11);
    lseek(fd,0,SEEK_SET);
    char buffer[11];
    read( fd,buffer,sizeof(buffer));
    close(fd);
    
    int fd1;
    fd1=open("file2.txt", O_CREAT | O_RDWR, 0666);
    write(fd,buffer,sizeof(buffer));
    close(fd1);
    return 0;
}