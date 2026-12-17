#include <glib.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

void func(gpointer data, gpointer user_data)
{
    int tmp =*(int*)data;
    printf("Executing task is %d...\n", tmp);
    sleep(1);
    printf("Task %d completed\n", tmp);
}

int main(int argc, char const *argv[])
{
    GThreadPool* pool = g_thread_pool_new(func,NULL,5,TRUE,NULL);
    int array[10];    //也可以创建在堆上，要注意释放的时机！
                    //在堆上和main的栈帧上的区别取决于g_thread_pool_free的第三个参数！！！
    for(int i=0;i<10;i++)
    {
        array[i] = i+1;
        g_thread_pool_push(pool,array+i,NULL);
    }
    g_thread_pool_free(pool,FALSE,TRUE);
    printf("All tasks completed\n");
    return 0;
}
