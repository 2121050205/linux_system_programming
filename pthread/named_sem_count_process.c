#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <semaphore.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char const *argv[])
{
    char *named_sem_name = "/name_sem_value";
    sem_t* sem = sem_open(named_sem_name,O_CREAT,0666,0);

    pid_t pid = fork();
    if(pid<0)
    {
        perror("fork");
    }
    else if(pid == 0){
        sleep(1);
        printf("这是子进程\n");
        sem_post(sem);
    }
    else{
        sem_wait(sem);
        printf("这是父进程\n");
        waitpid(pid,NULL,0);
    }

    if(sem_close(sem) == -1)
    {
        perror("sem_close");
    }
    if(pid>0)
    {
        if(sem_unlink(named_sem_name) == -1)
        {
            perror("sem_unlink");
        }
    }
    return 0;
}
