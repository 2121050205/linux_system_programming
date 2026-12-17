#include <sys/types.h>
#include <sys/wait.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
int main(int argc, char const *argv[])
{
    pid_t pid;
    int pipedes[2];
    if(argc != 2)
    {
        fprintf(stdout,"%s请填写需要传入的数据\n",argv[0]);
        return 0;
    }
    if(pipe(pipedes) == -1)
    {
        perror("创建管道失败：");
        exit(EXIT_FAILURE);
    }

    pid = fork();

    if(pid == -1)
    {
        perror("创建子进程失败");
        exit(EXIT_FAILURE);
    }
    if(pid == 0)   //子进程
    {
        close(pipedes[1]);
        char buf;
        char str[100] = {0};
        sprintf(str,"子进程%d开始读取数据\n",getpid());
        write(STDOUT_FILENO,str,strlen(str));
        while(read(pipedes[0],&buf,1) > 0)
        {
            write(STDOUT_FILENO,&buf,1);
        }
        //输出换行
        write(STDOUT_FILENO,"\n",1);
        close(pipedes[0]);
        exit(EXIT_SUCCESS);
    }
    else
    {           //父进程
        close(pipedes[0]);
        printf("父进程%d开始写数据\n",getpid());
        write(pipedes[1],argv[1],strlen(argv[1])); 
        close(pipedes[1]);   
        waitpid(pid,NULL,0);
        exit(EXIT_SUCCESS);
    }
    return 0;
}
