#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <semaphore.h>

int main() {

    char *shm_value_name = "shm_value";
    char *shm_sem_name = "unnamed_sem_shm_value";

    // 创建内存共享对象
    int value_fd = shm_open(shm_value_name, O_CREAT | O_RDWR, 0666);
    int sem_value_fd = shm_open(shm_sem_name, O_CREAT | O_RDWR, 0666);
    
    // 调整内存共享对象的大小
    ftruncate(value_fd, sizeof(int));
    ftruncate(sem_value_fd, sizeof(sem_t));
    
    // 将内存共享对象映射到共享内存区域
    int *value = mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE,
    MAP_SHARED, value_fd, 0);
    sem_t *sem_value = mmap(NULL, sizeof(sem_t), PROT_READ | PROT_WRITE,
    MAP_SHARED, sem_value_fd, 0);

    // 初始化共享变量的值
    *value = 1;
    sem_init(sem_value,0,1);    //进程间信号量同步 不能把参数写成线程间信号量同步，会卡死

    int pid = fork();
    if (pid > 0) {
        sem_wait(sem_value);
        int tmp = *value + 1;
        sleep(1);
        *value = tmp;
        sem_post(sem_value);
        // 等待子进程执行完毕
        waitpid(pid, NULL, 0);
        printf("this is father, child finished\n");
        printf("the final value is %d\n", *value);
    } 
    else if (pid == 0) {
        sem_wait(sem_value);

        int tmp = *value + 1;
        *value = tmp;
        sem_post(sem_value);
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

    if (munmap(sem_value, sizeof(int)) == -1)
    {
        perror("munmap sem_value");
    }
    if (close(sem_value_fd) == -1)
    {
        perror("close sem_value_fd");
    }

    // 如果调用时别的进程仍在使用共享对象，则等待所有进程释放资源后，才会销毁
    // shm_unlink 只能调用一次,这里在父进程中调用 shm_unlink
    if (pid > 0)
    {
        if (shm_unlink(shm_value_name) == -1)
        {
            perror("father shm_unlink shm_value_name");
        }
        if (shm_unlink(shm_sem_name) == -1)
        {
            perror("father shm_unlink shm_sem_name");
        }

    }
    return 0;
}