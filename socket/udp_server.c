#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>

#define handle_error(cmd, result) \
    if (result < 0)               \
    {                             \
        perror(cmd);              \
        return -1;                \
    }
int main(int argc, char const *argv[])
{
    int socket_server_fd,temp_result;
    char buf[1024];

    struct sockaddr_in server_addr,client_addr;
    memset(&server_addr,0,sizeof(server_addr));
    memset(&client_addr,0,sizeof(client_addr));

    inet_pton(AF_INET,"0.0.0.0",&server_addr.sin_addr);
    server_addr.sin_port = htons(6666);
    server_addr.sin_family = AF_INET;

    socket_server_fd = socket(AF_INET,SOCK_DGRAM,0);
    handle_error("socket",socket_server_fd);

    socklen_t server_addr_len = sizeof(server_addr);
    temp_result = bind(socket_server_fd,(struct sockaddr *)&server_addr,server_addr_len);
    handle_error("bind",temp_result);
    
    while(1){
        memset(buf, 0, sizeof(buf));

        socklen_t client_addr_len = sizeof(client_addr);
        ssize_t count =recvfrom(socket_server_fd,buf,1024,0,(struct sockaddr *)&client_addr,&client_addr_len);
        handle_error("sendto", count);
        printf("收到 = %zd字节数据\n", count);
        if(count == 4 && strncmp(buf,"EOF",3)== 0)
        {
           printf("received EOF from client, existing...\n"); 
           break;
        }
        else
        {
            printf("接收到%s %d的信息：%s\n",inet_ntoa(client_addr.sin_addr),ntohs(client_addr.sin_port),buf);
            strcpy(buf,"OK\n");
        }

        temp_result =sendto(socket_server_fd,buf,4,0,(struct sockaddr *)&client_addr,client_addr_len);
        handle_error("sendto", temp_result);
        
    }

    return 0;
}

