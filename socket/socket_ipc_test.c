#include <stdlib.h>
#include <stdio.h>
#include <stddef.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/stat.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>

struct sockaddr_un socket_addr;
char *buf;

#define SOCKET_PATH "unix_domain.socket"
#define SERVER_MODE 1
#define CLIENT_MODE 2
#define BUF_LEN 1024

void handle_error(char *err_msg)
{
    perror(err_msg);
    unlink(SOCKET_PATH);
    exit(-1);
}
void server_mode(int sockfd)
{
    int temp_result,client_fd;
    struct sockaddr_un sockaddr_client;
    socklen_t socket_addr_len = sizeof(socket_addr);
    
    temp_result = bind(sockfd,(struct sockaddr *)&socket_addr,socket_addr_len);
    if(temp_result < 0)
    {
        handle_error("bind");
    }
    
    temp_result = listen(sockfd,4);
    if(temp_result < 0)
    {
        handle_error("listen");
    }

    socklen_t sockaddr_client_len = sizeof(socket_addr);
    client_fd = accept(sockfd,(struct sockaddr *)&sockaddr_client,&sockaddr_client_len);
    if(client_fd < 0)
    {
        handle_error("accept");
    }

    while(1)
    {
        memset(buf,0,BUF_LEN);
        
        ssize_t message_len = recv(client_fd,buf,BUF_LEN,0);
        if(message_len == 4 && strncmp(buf,"EOF",3)== 0)
        {
           printf("收到客户端终止信号:%s\n",buf); 
           break;
        }
        else
        {
            printf("收到客户端%zd字节数据:%s\n", message_len-1,buf);
        }
        strcpy(buf,"OK\n"); //strcpy是覆盖写，因此不用清空buf

        message_len = send(client_fd,buf,strlen(buf),0);
        if(message_len < 0)
        {
            perror("send");
        }
    }
    unlink(SOCKET_PATH);
    close(client_fd);
}
void client_mode(int sockfd)
{
    int temp_result;
    socklen_t socket_addr_len = sizeof(socket_addr);
    temp_result = connect(sockfd,(struct sockaddr *)&socket_addr,socket_addr_len);
    if(temp_result < 0)
    {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    while(1)
    {   
        
        printf("请输入要发送的数据:\n");
        ssize_t read_count = read(STDIN_FILENO,buf,BUF_LEN);
        ssize_t message_len = send(sockfd,buf,read_count,0);
        if(message_len < 0)
        {
            perror("send");
            exit(EXIT_FAILURE);
        }

        if(message_len == 4 && strncmp(buf,"EOF",3)== 0)
        {
           printf("收到控制台终止信号:%s\n",buf); 
           break;
        }
        else
        {
            //一定要注意这一行代码的作用，还要注意它的位置
            //buf虽然是全局变量，程序启动后，一个server进程执行server_mode，一个client进程执行client_mode
            //这是两个独立进程，操作系统分配独立的虚拟内存
            //因此，本质不是共享buf，而是通过内核中的“socket内核收发缓冲区”中转
            memset(buf,0,BUF_LEN);
            message_len = recv(sockfd,buf,BUF_LEN,0);
            if(message_len < 0)
            {
                perror("recv");
                exit(EXIT_FAILURE);
            }
             
            printf("接收到服务端信息:%s",buf);
        }
        
    }
    shutdown(sockfd,SHUT_WR);
    
}

int main(int argc, char const *argv[])
{
    int fd,mode=0;
    //通过main传参的方式，指定执行客户端或者服务端的代码
    if(argc == 1 || strncmp(argv[1],"server",6) == 0)
    {
        mode = SERVER_MODE;
    }
    else if (strncmp(argv[1],"client",6) == 0)
    {
        mode = CLIENT_MODE;
    }
    else{
        perror("参数错误：");
        exit(EXIT_FAILURE);
    }

    //创建socket IPC通信
    memset(&socket_addr,0,sizeof(socket_addr));
    buf = malloc(BUF_LEN);
    socket_addr.sun_family = AF_UNIX;
    strcpy(socket_addr.sun_path,SOCKET_PATH);

    fd = socket(AF_UNIX,SOCK_STREAM,0);
    if(fd <0)
    {
        handle_error("fd");
    }

    switch(mode)
    {
    case SERVER_MODE:
        server_mode(fd);
        break;
    case CLIENT_MODE:
        client_mode(fd);
        break;
    default:
        break;
    }

    close(fd);
    free(buf);
    return 0;
}
