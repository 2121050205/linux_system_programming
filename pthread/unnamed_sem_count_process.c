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
    char *shm_name = "/name";
    ;

    int fd_shm = shm_open(shm_name,O_CREAT|O_RDWR,0664);
    ftruncate(fd_shm,sizeof(sem_t));
    sem_t *sem_share = mmap(NULL,sizeof(sem_t),PROT_READ|PROT_WRITE,MAP_SHARED,fd_shm,0);

    sem_init(sem_share,1,0);

    pid_t pid = fork();
    if(pid<0)
    {
        perror("fork");
    }
    else if(pid == 0){
        sleep(1);
        printf("这是子进程\n");
        sem_post(sem_share);
    }
    else{
        sem_wait(sem_share);
        printf("这是父进程\n");
        waitpid(pid,NULL,0);
    }
    if(pid>0)
    {
        if(sem_destroy(sem_share) == -1)
        {
            perror("sem_destroy");
        }
    }
    if(munmap(sem_share,sizeof(sem_t)) == -1)
    {
        perror("munmap");
    }
    if(close(fd_shm) == -1)
    {
        perror("close");
    }
    if(pid>0)
    {
        if(shm_unlink(shm_name) == -1)
        {
            perror("shm_unlink");
        }
    }
    return 0;
}
