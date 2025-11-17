#include<stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main()
{
    mkfifo("fifo", 0777);
    mkfifo("message", 0777);

    int fd;

    // Write to fifo
    fd = open("fifo", O_WRONLY);
    write(fd, "hello\n", 6);
    close(fd);

    // Read from message
    fd = open("message", O_RDONLY);
    char buf[10] = {0};
    read(fd, buf, sizeof(buf));
    printf("A received: %s", buf);
    close(fd);

    return 0;
}
