#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <unistd.h>
#define handle_error(cmd, result) \
    if (result < 0)               \
    {                             \
        perror(cmd);              \
        return -1;                \
    }

void* read_from_client(void* arg)
{
    int client_fd = *(int*)arg;
    char* read_buf = NULL;
    read_buf = malloc(sizeof(char)*1000);
    ssize_t read_count;

    while(read_count = recv(client_fd,read_buf,1000,0))
    {
        if(read_count < 0)
        {
            perror("recv");
        }
        fputs(read_buf,stdout);
    }
    printf("收到客户端终止请求，断开连接：\n");
    free(read_buf);

    return NULL;
}

void* write_to_client(void* arg)
{
    int client_fd = *(int*)arg;
    char* write_buf = NULL;
    write_buf = malloc(sizeof(char) * 1000);
    ssize_t write_count;
    
    while(fgets(write_buf,1000,stdin) != NULL)
    {
        write_count = send(client_fd,write_buf,1000,0);
        if(write_count < 0)
        {
            perror("write_count");
        }
    }
    shutdown(client_fd,SHUT_WR);
    printf("收到命令行终止请求，断开连接：\n");
    free(write_buf);
    
    return NULL;
}
int main(int argc, char const *argv[])
{
    int socket_server_fd,socket_client_fd;
    int result_temp;
    pthread_t read_pid, write_pid;

    // 声明sockaddr_in结构体，清零，赋值
    struct sockaddr_in server_addr,client_addr;

    memset(&server_addr,0,sizeof(server_addr));
    memset(&client_addr,0,sizeof(client_addr));

    //server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    inet_pton(AF_INET,"127.0.0.1",&server_addr.sin_addr);
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(6666);

    // 创建socket连接
    socket_server_fd = socket(AF_INET,SOCK_STREAM,0);
    handle_error("socket",socket_server_fd);

    // 绑定地址
    result_temp = bind(socket_server_fd,(struct sockaddr *)&server_addr,sizeof(server_addr));
    handle_error("bind",result_temp);

    // 进入监听模式
    result_temp = listen(socket_server_fd,128);
    handle_error("listen",result_temp);

    // 接受第一个client的连接
    socklen_t client_addr_len = sizeof(client_addr);
    socket_client_fd = accept(socket_server_fd,(struct sockaddr *)&client_addr,&client_addr_len);
    handle_error("accept",socket_client_fd);

    printf("和客户端%s,端口%d,文件描述符%d建立了连接\n",
        inet_ntoa(client_addr.sin_addr),ntohs(client_addr.sin_port),socket_client_fd);
    
    //创建读线程和写线程，主线程阻塞等待
    pthread_create(&read_pid,NULL,read_from_client,(void *)&socket_client_fd);
    pthread_create(&write_pid,NULL,write_to_client,(void *)&socket_client_fd);

    pthread_join(read_pid,NULL);
    pthread_join(write_pid,NULL);

    printf("关闭资源\n"); 
    close(socket_server_fd);
    close(socket_client_fd);
    return 0;
}
