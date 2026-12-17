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
    char* write_buf = NULL;
    read_buf = malloc(sizeof(char)*1024);
    if (!read_buf)
    {
        printf("服务端读缓存创建异常，断开连接\n");
        free(read_buf);
        shutdown(client_fd, SHUT_RD);
        close(client_fd);
        perror("malloc server write_buf");
        return NULL;
    }
    write_buf = malloc(sizeof(char)*1024);
    if (!write_buf)
    {
        printf("服务端写缓存创建异常，断开连接\n");
        free(read_buf);
        shutdown(client_fd, SHUT_WR);
        close(client_fd);
        perror("malloc server write_buf");
        return NULL;
    }
    ssize_t count,send_count;

    while(count = recv(client_fd,read_buf,1000,0))
    {
        if(count < 0)
        {
            perror("recv");
        }
        printf("从%d收到信息: %s\n", client_fd, read_buf);

        strcpy(write_buf, "收到~\n");
        send_count = send(client_fd, write_buf, 1024, 0);
        if (send_count < 0)
        {
            perror("send");
        }

    }
    printf("客户端client_fd: %d请求关闭连接......\n", client_fd);
    printf("释放client_fd: %d资源\n", client_fd);
    close(client_fd);
    free(read_buf);
    free(write_buf);

    return NULL;
}

int main(int argc, char const *argv[])
{
    int socket_server_fd;
    int result_temp;

    // 声明sockaddr_in结构体，清零，赋值
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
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

    // 循环接受若干个client的连接
    while(1)
    {
        pthread_t read_pid;
        int socket_client_fd;
        socklen_t clientaddr_len = sizeof(client_addr);
        socket_client_fd = accept(socket_server_fd,(struct sockaddr *)&client_addr,&clientaddr_len);

        //创建读线程，主线程继续运行
        pthread_create(&read_pid,NULL,read_from_client,(void *)&socket_client_fd);

        pthread_detach(read_pid);
       
    }
    printf("关闭资源\n"); 
    close(socket_server_fd);
    return 0;
}
