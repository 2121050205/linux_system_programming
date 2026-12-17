#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <string.h>
int main(int argc, char const *argv[])
{
    int fd;
    char *addr;
    pid_t pid;
    char shm_name[100]={0};
    sprintf(shm_name,"/letter%d",getpid());

    //创建共享内存对象
    fd = shm_open(shm_name,O_RDWR|O_CREAT,0644);
    
    //设置共享内存对象大小
    if(ftruncate(fd,1000) < 0)
    {
        perror("ftruncate");
        exit(EXIT_FAILURE);
    }

    //内存映射
    addr = mmap(NULL,1000,PROT_READ|PROT_WRITE,MAP_SHARED,fd,0);
    if(addr == MAP_FAILED)
    {
        perror("mmap");
        exit(EXIT_FAILURE);
    }

    //关闭
    close(fd);
    
    //进行通讯,选用父子进程进行通信
    pid = fork();
    if(pid < 0)
    {
        perror("fork");
        exit(EXIT_FAILURE);
    }
    if(pid == 0)
    {
        strcpy(addr,"你是个好人\n");
        printf("子进程%d给%d传递信息: %s",getpid(),getppid(),addr);
    }else
    {
        waitpid(pid,NULL,0);
        printf("父进程%d收到子进程%d信息:%s",getpid(),pid,addr);
        //取消映射
        int re = munmap(addr,1000);
        if(re == -1)
        {
            perror("munmap");
            exit(EXIT_FAILURE);
        }
    }
    
    //释放共享内存对象
    shm_unlink(shm_name);

    return 0;
}
