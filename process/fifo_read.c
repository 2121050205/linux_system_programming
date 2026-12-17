#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

int main(int argc, char const *argv[])
{
    char *pipe_path = "/tmp/fifo";
    int fd;
    ssize_t read_num;

    //打开有名管道
    fd = open(pipe_path,O_RDONLY);

    //异常检测
    if (fd == -1)
    {
        perror("open failed");
        exit(EXIT_FAILURE);
    }

    //从管道中读数据到缓冲区
    char buf[100];
    while((read_num = read(fd,buf,sizeof(buf))) > 0)
    {
        //将缓冲区数据写入标准输出
        write(STDOUT_FILENO,buf,read_num);
    }
    
    //读取异常
    if(read_num < 0)
    {
        perror("read");
        close(fd);
        exit(EXIT_FAILURE);
    }

    //正常退出
    printf("接收管道退出\n");
    close(fd);
    return 0;
    
}
