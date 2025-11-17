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

    // Read from fifo
    fd = open("fifo", O_RDONLY);
    char buf[10] = {0};
    read(fd, buf, sizeof(buf));
    printf("B received: %s", buf);
    close(fd);

    // Write to message
    fd = open("message", O_WRONLY);
    write(fd, "hi\n", 3);
    close(fd);

    return 0;
}
