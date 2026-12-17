#include<stdio.h>
#include<stdlib.h>


int main()
{
    //使用标准库函数创建子进程
    //int system (const char *__command)
    //return:成功返回0,失败返回失败编号
    //const char *__command 使用Linux命令直接创建子进程
    int sysR = system("ping -c 10 www.atguigu.com");
    if (sysR != 0)
    {
        
        perror("system");
        exit(EXIT_FAILURE);
    }
    
    return 0;
}
