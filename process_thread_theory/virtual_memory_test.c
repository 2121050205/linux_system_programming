#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
int main(int argc, char const *argv[])
{
    int value = 88;
    pid_t pid = fork();
    if(pid < 0){
        perror("fork");
        exit(EXIT_FAILURE);
    }
    else if(pid == 0){
        value = 100;
        printf("子进程中 value 的内容是: %d\nvalue 所在的地址是: %p\n", value,&value);
    }
    else{
        sleep(1);
        printf("父进程中 value 的内容是: %d\nvalue 所在的地址是: %p\n", value,&value);
    }
    return 0;
}
