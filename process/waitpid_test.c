#include <unistd.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char const *argv[])
{
    int sub_process_status;
    pid_t pid = fork();
    if(pid == -1)
    {
        perror("创建子进程失败\n");
        return 1;
    }
    else if(pid == 0)    //执行子进程逻辑
    {
        char *maw_name = "gaige";
        //int execve (const char *__path, char *const __argv[],
		//   char *const __envp[])
        char *args[] = {"/usr/bin/ping","-c","10","www.atguigu.com",NULL};
        char *envp[] = {NULL}; 
        printf("父进程%d创建子进程%d,子进程%dping10次\n",getppid(),getpid(),getpid());
        //fflush(stdout);stdouts是行缓冲，遇到\n才会刷新缓冲区到屏幕，
        //没有换行，内容留在内存缓冲区，遇到execve替换程序，缓冲区直接销毁
        int exec = execve(args[0],args,envp);
        if(exec == -1)
        {
            perror("execve\n");
            return 1;
        }
    }
    else{          //执行父进程逻辑
        
        printf("%d创建了子进程%d,并且正在等待子进程\n",getpid(),pid);
        waitpid(pid,&sub_process_status,0);
    }
    printf("父进程等待子进程完成\n");
    return 0;
}
