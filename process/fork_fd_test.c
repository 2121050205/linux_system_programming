#include<stdio.h>
#include<sys/types.h>
#include<unistd.h>
#include<fcntl.h>
#include<stdlib.h>
#include<string.h>

int main()
{
    //fork之前
    int fd = open("io.txt",O_CREAT |O_WRONLY| O_APPEND ,0644);
    if(fd == -1)
    {
        perror("open");
        exit(EXIT_FAILURE);
    }
    char buffer[1024]; //创建缓冲区

    pid_t pid = fork();
    if(pid == -1)
    {
        perror("fork");
        exit(EXIT_FAILURE);
    }else if(pid == 0) //子进程执行的部分
    {
        strcpy(buffer,"这是子进程写入的内容\n");   //char *strcpy (char *__restrict __dest, const char *__restrict __src)
        printf("这是子进程写入的内容\n");
    }
    else
    {
        sleep(1);
        strcpy(buffer,"这是父进程写入的内容\n");
        printf("这是父进程写入的内容\n");
    }

    ssize_t write_bytes = write(fd,buffer,strlen(buffer));
    if(write_bytes == -1)
    {
        perror("write");
        close(fd);
        exit(EXIT_FAILURE);
    }

    if(pid == 0)
    {
        printf("子进程写入完毕\n");
        close(fd);   //只关闭子进程的fd，本质是引用计数减一
    }else
    {
        printf("父进程写入完毕\n");
        close(fd); //只关闭父进程的fd，也是引用计数减一，此时引用计数为0,关闭struct file
    }


    
}