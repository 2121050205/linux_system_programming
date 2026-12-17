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
    char *mq_name = "/father_son_mq";


    //mq_open创建消息队列
    mqd_t mqdes = mq_open(mq_name,O_CREAT|O_RDWR,0664,&attr);
    if(mqdes == (mqd_t)-1)
    {
        perror("mq_open");
        exit(EXIT_FAILURE);
    }
    
    //创建子进程
    pid_t pid = fork();
    if(pid < 0 )
    {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    if(pid == 0)
    {
        char recv_buf[100];
        struct timespec time_struct;
        for(int i = 0; i < 10;i++)
        {
            memset(recv_buf,0,100);
            clock_gettime(0,&time_struct);
            time_struct.tv_sec += 15;
            if(mq_timedreceive(mqdes,recv_buf,100,NULL,&time_struct) < 0)
            {
                perror("timedreceive");
            }

            printf("子进程第%d次收到父进程消息:%s\n",(i+1),recv_buf);
        }

    }
    else{   
        char send_buf[100];
        struct timespec time_struct;
        for(int i = 0; i < 10;i++)
        {
            memset(send_buf,0,100);
            sprintf(send_buf,"父进程第%d次给子进程发送的消息",(i+1));
            clock_gettime(0,&time_struct);
            time_struct.tv_sec +=5;

            if(mq_timedsend(mqdes,send_buf,100,0,&time_struct) < 0)
            {
                perror("timsdsend");
            }
            
            printf("第%d次给子进程发送消息成功\n",(i+1));
            sleep(1);
            
            
        }

    }

    //释放消息队列文件描述符需要父子进程都进行
    close(mqdes);  

    //释放创建的消息队列只需要一次，消息队列是公共的
    if(pid >0 )
    {
        mq_unlink(mq_name);
    }
    return 0;
}
