#include <fcntl.h>
#include <sys/stat.h>
#include <mqueue.h>
#include <stdio.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
int main(int argc, char const *argv[])
{

    //mq_attr属性结构体
    struct mq_attr attr;
    attr.mq_msgsize = 100;
    attr.mq_maxmsg = 10;
    //创建消息队列用不到
    attr.mq_flags = 0;
    attr.mq_curmsgs = 0;
    char *mq_name = "/producer_mq";


    //mq_open创建消息队列
    mqd_t mqdes = mq_open(mq_name,O_CREAT|O_RDWR,0664,&attr);
    if(mqdes == (mqd_t)-1)
    {
        perror("mq_open");
        exit(EXIT_FAILURE);
    } 

    char write_buf[100];
    struct timespec time_struct;
    while(1)
    {
        memset(write_buf,0,100);
        clock_gettime(0,&time_struct);
        time_struct.tv_sec += 5;

        ssize_t read_count = read(STDIN_FILENO,write_buf,100);
        if(read_count <0)      //接收控制台信息出现错误
        {
            perror("read");
            continue;
        }
        else if(read_count == 0)    //ctrl+d,关闭控制台输入
        {
            printf("EOF,exit...");   //给消费者发送停止信息
            char eof = EOF;
            if(mq_timedsend(mqdes,&eof,1,0,&time_struct) == -1)
            {
                perror("mq_timedsend");
            }
            break;  
        }
        else     //正常接收控制台输入，然后发送给消息队列
        {
            if(mq_timedsend(mqdes,write_buf,strlen(write_buf),0,&time_struct) == -1)
            {
                perror("mq_timedsend");
            }
            else{
            printf("已经接收到控制台的信息，并发送给消息队列\n");
            }
        }
    }
    
    
    //释放消息队列文件描述符需要父子进程都进行
    close(mqdes);  

    //释放消息队列只需一次，思考应该在生产者还是消费者释放？
    return 0;
}
