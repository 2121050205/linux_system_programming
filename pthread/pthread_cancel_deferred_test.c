#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
void * task(void *arg)
{
    printf("pthread start\n");

    sleep(1);
    printf("pthread runing\n");

    pthread_testcancel();    // 取消点函数
    printf("pthread end\n");

}
int main(int argc, char const *argv[])
{
    pthread_t thread;
    void *res;

    pthread_create(&thread,NULL,task,NULL);     //创建进程
    
    if (pthread_cancel(thread) != 0)         //取消进程并异常判断
    {
        perror("pthread_cancel");
    }
    sleep(2);
    pthread_join(thread, &res);

    if (res == PTHREAD_CANCELED)
    {
        printf("Thread was canceled\n");
    }
    else
    {
        printf("Thread was not canceled, exit code: %ld\n", (long)res);
    }

    return 0;
}
