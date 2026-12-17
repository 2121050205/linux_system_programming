#include<stdio.h>
#include<sys/types.h>
#include<unistd.h>

int main()     
{
    printf("我在%d学习\n",getpid());
    //__pid_t fork (void)
    pid_t pid = fork();

    

    if(pid < 0)
    {
        printf("创建子进程失败");
        return 1;
    }else if (pid == 0)
    {
        printf("子进程%d是由父进程%d创建\n",getpid(),getppid());
    }else
    {
        
        printf("父进程%d创建了子进程%d\n",getpid(),pid);

    }

    
    return 0;
}