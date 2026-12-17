#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
int main()
{
    char *name = "haige";

    char *args[] = {"/home/czh/桌面/20260812/process/secondFloor",name,NULL};

    char *envp[] = {"PATH=/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin:/usr/games:/usr/local/games:/snap/bin:/snap/bin",NULL};

    /*exec 系列函数 父进程跳转进入一个新进程
    推荐使用 execve
    char *__path: 需要执行程序的完整路径名
    char *const __argv[]: 指向字符串数组的指针 需要传入多个参数
    (1) 需要执行的程序命令(同*__path)
    (2) 执行程序需要传入的参数
    (3) 最后一个参数必须是 NULL
    char *const __envp[]: 指向字符串数组的指针 需要传入多个环境变量参数
    (1) 环境变量参数 固定格式 key=value
    (2) 最后一个参数必须是 NULL
    return: 成功就回不来了 下面的代码都没有意义
    失败返回-1
    int execve (const char *__path, char *const __argv[], char *const
    __envp[])
    */
    printf("编号%d,父进程编号%d,我跟海哥上二楼\n",getpid(),getppid());
    int re = execve(args[0],args,envp);

    if(re == -1)
    {
        perror("execve");
    }
    return 0;
}
