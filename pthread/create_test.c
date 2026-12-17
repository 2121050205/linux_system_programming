#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define BUF_LEN 1024

char *buf;

void *input_pthread(void *argv)
{
    int i = 0;
    while(1)
    {
        char c = fgetc(stdin);
        if(c && c != 'c')
        {   
            buf[i++] = c;

            if(i >= BUF_LEN)  i= 0;
        }
    }
}

void *output_pthread(void *argv)
{
    int i = 0;
    while(1)
    {
        if(buf[i])
        {
            //从缓冲区读取一个字节
            fputc(buf[i],stdout);
            //将读过的地方置0
            buf[i++] = 0;
            //越界处理
            if(i >= BUF_LEN)
            {
                i = 0;
            }
        }
        else
        {
            sleep(1);
        }

    }
    


}
int main(int argc, char const *argv[])
{
    /* code */
    pthread_t thread_input;
    pthread_t thread_output;

    buf = malloc(BUF_LEN);
    for (int i = 0; i < BUF_LEN; i++)
    {
    buf[i] = 0;
    }

    pthread_create(&thread_input,NULL,input_pthread,NULL);
    pthread_create(&thread_output,NULL,output_pthread,NULL);

    pthread_join(thread_input, NULL);
    pthread_join(thread_output, NULL);
    free(buf);
    return 0;
}
