#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define BUFFER_SIZE 5
int buffer[BUFFER_SIZE];
int count = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

void* pthread_consumer(void* arg)
{
    //获取锁
    pthread_mutex_lock(&mutex);
    while(1)
    {
        if(count == 0)  //缓冲区为空
        {
            pthread_cond_signal(&cond);  //唤醒生产者线程
            pthread_cond_wait(&cond,&mutex);   ////释放锁进入条件变量等待队列，被唤醒才会接着执行下一句
            
        }else
        {        
        printf("读取了一个元素:%d\n",buffer[--count]);
        }
    }
}
void* pthread_producer(void* arg)
{
    int item = 1;
    //获取锁
    pthread_mutex_lock(&mutex);
    while(1)
    {
        if(count == BUFFER_SIZE)  //缓冲区满
        {
            pthread_cond_signal(&cond);
            pthread_cond_wait(&cond,&mutex);   //释放锁进入条件变量等待队列，被唤醒才会接着执行
              //唤醒消费者线程
        }else{
            buffer[count++] = item++;
            printf("写入了一个元素:%d\n",buffer[count - 1]);
        }
        

    }
}

int main(int argc, char const *argv[])
{
    //创建线程
    pthread_t consumer,producer;
    
    pthread_create(&consumer,NULL,pthread_consumer,NULL);
    pthread_create(&producer,NULL,pthread_producer,NULL);

    //主线程阻塞等待子线程
    pthread_join(consumer,NULL);
    pthread_join(producer,NULL);

    return 0;
}




