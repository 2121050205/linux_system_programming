#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
void signal_test(int signal_num)
{
    printf("收到终止信号，正在结束...");
    exit(signal_num);
}
int main(int argc, char const *argv[])
{
    if(signal(SIGINT,signal_test) == SIG_ERR)
    {
        perror("signal:");
        return 1;
    }
    while(1)
    {
        sleep(1);
        printf("睡眠一秒\n");
    }    
    return 0;
}
