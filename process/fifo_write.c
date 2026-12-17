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

    //创建有名管道
    int rt_fifo = mkfifo(pipe_path,0664);

    //我们不建议重复使用上次未清理的管道，因此使用unlink在最后释放管道
    if(rt_fifo == -1)
    {
        perror("mkfifo异常");  //perror是把errno转换成人类可读的异常原因
        if(errno != 17) exit(EXIT_FAILURE);  //errno=17（对应文件已存在）
    }

    //打开有名管道
    fd = open(pipe_path,O_WRONLY);

    //异常检测
    if (fd == -1)
    {
    perror("open failed");
    exit(EXIT_FAILURE);
    }

    //写入数据
    char buf[100];
    while((read_num = read(STDIN_FILENO,buf,sizeof(buf))) > 0)
    {
        write(fd,buf,read_num);

    }

    //异常结束
    if(read_num<0)
    {
        perror("read");
        close(fd);
        exit(EXIT_FAILURE);
    }

    //正常结束
    printf("发送管道退出\n");
    //释放管道并异常检测
    while(unlink(pipe_path) < 0)
    {
        perror("unlink");
    }
    close(fd);
    return 0;
}
