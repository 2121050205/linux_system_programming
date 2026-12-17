#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#define THREAD_COUNT 20000
// static pthread_mutex_t counter_mutex = PTHREAD_MUTEX_INITIALIZER;
// void* task(void* arg)
// {
//     int* num = (int*)arg;
//     pthread_mutex_lock(&counter_mutex);
//     (*num)++;
//     pthread_mutex_unlock(&counter_mutex);
// }
// int main(int argc, char const *argv[])
// {
//     int num = 0;
//     pthread_t thread[THREAD_COUNT];
//     for(int i = 0;i < THREAD_COUNT;i++)
//     {
//         pthread_create(thread+i, NULL, task, (void*)&num);
//     }
//     for(int j = 0;j < THREAD_COUNT;j++)
//     {
//         pthread_join(thread[j], NULL);
//     }
//     printf("Final value of num: %d\n", num);
//     return 0;
// }

static pthread_mutex_t mutex_count = PTHREAD_MUTEX_INITIALIZER;
void* task(void* arg)
{
    int* point = (int*)arg;
    pthread_mutex_lock(&mutex_count);
    for(int i = 0;i < THREAD_COUNT;i++)
    {
        (*point)++;
    }
    pthread_mutex_unlock(&mutex_count);
    return NULL;

}
int main(int argc, char const *argv[])
{
    int num = 0;   //记录两个线程真正加的次数
    int count = 0; //记录发生竞争的次数
    pthread_t thread_second;
    pthread_t thread_first;
    for(int i = 0;i < 100000;i++)
    {
        pthread_create(&thread_first, NULL, task, (void*)&num);
        pthread_create(&thread_second, NULL, task, (void*)&num);

        pthread_join(thread_first, NULL);
        pthread_join(thread_second, NULL);

        if(num != 40000)
        {
            count++;
        }
        num = 0; 
    }
    printf("Number of race conditions detected: %d\n", count);
    return 0;

}
