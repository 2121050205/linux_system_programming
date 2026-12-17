#include <stdio.h>
#include <unistd.h>
#include <semaphore.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

sem_t *full;   
sem_t *empty;
int shard_num;
time_t current_time;
int rand_num()
{
    srand(time(NULL));
    return rand();
}

void* producer_func(void*)
{
    for(int i=0;i<10;i++)
    {
        sem_wait(empty);
        printf("\n==========> 第 %d 轮数据传输 <=========\n", i + 1);
        sleep(1);
        shard_num = rand_num();
        sem_post(full);
    }

}

void* comsumer_func(void*)
{
    for(int i=0;i<10;i++)
    {
        sem_wait(full);
        printf("\n==========> 第 %d 轮数据接收：%d <=========\n", i + 1,shard_num);
        sem_post(empty);
    }
}

int main(int argc, char const *argv[])
{
    full = malloc(sizeof(sem_t));
    empty = malloc(sizeof(sem_t));

    sem_init(full,0,0);
    sem_init(empty,0,1);

    pthread_t producer,consumer;
    pthread_create(&producer,NULL,producer_func,NULL);
    pthread_create(&consumer,NULL,comsumer_func,NULL);

    pthread_join(producer,NULL);
    pthread_join(consumer,NULL);

    sem_destroy(full);
    sem_destroy(empty);

    return 0;
}

