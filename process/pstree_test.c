#include<stdio.h>
#include<sys/types.h>
#include<unistd.h>
#include <sys/types.h>
int main(int argc, char const *argv[])
{
    char *name = "ergou";
    __pid_t pid = fork();
    if(pid == -1)
    {
        perror("创建子进程失败\n");
        return 1;
    }else if(pid == 0)    //执行子进程逻辑
    {
        char *maw_name = "gaige";
        //int execve (const char *__path, char *const __argv[],
		//   char *const __envp[])
        char *args[] = {"/home/czh/桌面/20260812/process/secondFloor",name,NULL};
        char *envp[] = {NULL}; 
        int exec = execve(args[0],args,envp);
        if(exec == -1)
        {
            perror("execve\n");
            return 1;
        }

    }else
    {
        
        printf("%d创建了子进程%d\n",getpid(),pid);
        int bye = fgetc(stdin);
    }
    
    
    return 0;
}
