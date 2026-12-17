#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
int main(int argc, char const *argv[])
{
    FILE *file = fopen("/home/czh/20260812/socket/io.txt","a");
    if(file == NULL)
    {
        perror("fopen");
        return 1;   // 注意写的时候漏了
    }

    setvbuf(file,NULL,_IONBF,0);

    fprintf(file,"hello");

    //fflush(file);

    char* args[] = {"/usr/bin/ping","-c","2","www.atguigu.com",NULL};
    char* envp[] = {NULL};
    execve(args[0],args,envp);
    perror("execve");

    return 0;
}



