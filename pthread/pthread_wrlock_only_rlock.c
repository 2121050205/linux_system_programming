#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

pthread_rwlock_t read_lock;
int share_data = 0;

void* writer_fun(void* arg)
{
    int tmp = share_data+1;
    sleep(1);       //尝试注释
    share_data = tmp;
    printf("%s结果是%d：\n",(char*)arg,share_data);
    return NULL;
}

void* reader_fun(void* arg)
{
    pthread_rwlock_rdlock(&read_lock);
   
    printf("%s结果是%d：\n",(char*)arg,share_data);

    pthread_rwlock_unlock(&read_lock);
    return NULL;
}

int main(int argc, char const *argv[])
{

    pthread_t writer1,writer2,reader1,reader2,reader3,reader4;
    pthread_rwlock_init(&read_lock,NULL);

    pthread_create(&writer1,NULL,writer_fun,"writer1");
    pthread_create(&writer2,NULL,writer_fun,"writer2");

    sleep(2);

    pthread_create(&reader1,NULL,reader_fun,"reader1");
    pthread_create(&reader2,NULL,reader_fun,"reader2");
    pthread_create(&reader3,NULL,reader_fun,"reader3");
    pthread_create(&reader4,NULL,reader_fun,"reader4");

    pthread_join(writer1,NULL);
    pthread_join(writer2,NULL);
    pthread_join(reader1,NULL);
    pthread_join(reader2,NULL);
    pthread_join(reader3,NULL);
    pthread_join(reader4,NULL);

    pthread_rwlock_destroy(&read_lock)
    return 0;
}
