#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <semaphore.h>

int main() {

    char *shm_name = "shm_value";
    // 创建内存共享对象
    int value_fd = shm_open(shm_name, O_CREAT | O_RDWR, 0666);
    
    // 调整内存共享对象的大小
    ftruncate(value_fd, sizeof(int));
 
    // 将内存共享对象映射到共享内存区域
    int *value = mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE,
    MAP_SHARED, value_fd, 0);
    // 初始化共享变量的值
    *value = 1;

    char *named_sem_name = "named_sem_value";
    sem_t* sem = sem_open(named_sem_name,O_CREAT,0666,1);

    pid_t pid = fork();
    if (pid > 0) {
        sem_wait(sem);
        int tmp = *value + 1;
        sleep(1);
        *value = tmp;
        sem_post(sem);
        // 等待子进程执行完毕
        waitpid(pid, NULL, 0);
        printf("this is father, child finished\n");
        printf("the final value is %d\n", *value);
    } 
    else if (pid == 0) {
        sem_wait(sem);

        int tmp = *value + 1;
        *value = tmp;
        sem_post(sem);
    } 
    else {
        perror("fork");
    }

    // 无论父子进程都应该解除共享内存的映射，并关闭共享对象的文件描述符
    if (munmap(value, sizeof(int)) == -1)
    {
        perror("munmap value");
    }
    if (close(value_fd) == -1)
    {
        perror("close value");
    }

    if (sem_close(sem))
    {
        perror("sem_close");
    }


    // 如果调用时别的进程仍在使用共享对象，则等待所有进程释放资源后，才会销毁
    // shm_unlink 只能调用一次,这里在父进程中调用 shm_unlink
    if (pid > 0)
    {
        if (shm_unlink(shm_name) == -1)
        {
            perror("father shm_unlink");
        }
        if (sem_unlink(named_sem_name) == -1)
        {
            perror("father sem_unlink ");
        }

    }
    return 0;
}