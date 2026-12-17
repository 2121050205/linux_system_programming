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

    char read_buf[100];
    struct timespec time_struct;
    while(1)
    {
        memset(read_buf,0,100);
        clock_gettime(0,&time_struct);
        time_struct.tv_sec += 5;
    
        if(mq_timedreceive(mqdes,read_buf,100,NULL,&time_struct) == -1)
        {
            perror("mq_timedreceive");
        }
        else
        {
            char eof = EOF;
            if(read_buf[0] == EOF)
            {
                printf("接收到生产者的结束信息，准备结束\n");
                break;
            }
            printf("接收到生产者发来的信息：%s",read_buf);
        }
    }
    //释放消息队列文件描述符生产者和消费者都需要
    close(mqdes);  

    //释放消息队列只需一次，思考应该在生产者还是消费者释放？
    mq_unlink(mq_name);
    return 0;
}
