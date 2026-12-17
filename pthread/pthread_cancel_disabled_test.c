#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
void * task(void *arg)
{
    printf("pthread start\n");
    pthread_setcancelstate(PTHREAD_CANCEL_DISABLE,NULL);   //设置取消状态是disabled
    printf("pthread_cancel_state is disable\n:");

    pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS,NULL);

    printf("pthread runing\n");
    sleep(1);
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
