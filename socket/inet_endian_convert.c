#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

int main(int argc, char const *argv[])
{
    struct sockaddr_in server_sockaddr_in;
    struct in_addr server_in_addr;
    //in_addr_t server_in_addr_t;

    memset(&server_sockaddr_in,0,sizeof(server_sockaddr_in));
    memset(&server_in_addr,0,sizeof(server_in_addr));
    memset(&server_in_addr_t,0,sizeof(server_in_addr_t));

    // 打印 16 进制 IP 地址作为对照
    printf("192.168.0.121十六进制表示为%x %x %x %x\n",192,168,0,121);

    // 字符串转 in_addr 结构体,只能用于IP协议
    inet_aton("192.168.0.121",&server_in_addr);
    printf("192.168.0.121的网络字节序是：%x\n",server_in_addr.s_addr);

    // 字符串转 in_addr 结构体,用于多种协议
    inet_pton(AF_INET,"192.168.0.121",&server_in_addr.s_addr);
    printf("inet_pton的网络字节序是：%x\n",server_in_addr.s_addr);

    // 结构体转化为字符串
    printf("IP:%s\n",inet_ntoa(server_in_addr));

    // 打印本地网络地址部分
    printf("IP的网络号%x\n",inet_netof(server_in_addr));

    // 打印网络号部分
    printf("IP的主机号：%x\n",inet_lnaof(server_in_addr));
    // 使用本地网络地址和网络号可以拼接成 in_addr
    // 以网络字节序 16 进制打印拼接的地址
    // 打印拼接的地址
    return 0;
}
