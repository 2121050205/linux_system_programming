#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
void * task(void *arg)
{
    printf("pthread start\n");
    pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS,NULL);   //设置取消类型异步取消or推迟取消
    printf("pthread runing\n");
    int i=0;
    while(1)
    {
        printf("%d\n",i++);
    }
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

    if (res == PTHREAD_CANCELED)   //线程cancel（终止方式），join（回收方式）拿到的是PTHREAD_CANCELED（即 (void*)-1）
    {
        printf("Thread was canceled\n");
    }
    else
    {
        printf("Thread was not canceled, exit code: %ld\n", (long)res);
    }

    return 0;
}
