#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include <string.h>

typedef struct Result  //线程退出时，把这个结构体指针当返回值
{
char *p;
int len;
}Result;
void* red_pthread(void* arg)    //线程函数
{
    Result* result = malloc(sizeof(Result));           //堆上申请结构体，用于pthread_exit的返回值
                                                     //存放函数的传参
    char *stdin_input = malloc(101);      // 存放标准输入的内容
    while(1)
    {                       
        fgets(stdin_input,100,stdin);     //如果stdin和函数的传参相等就执行红玫瑰离开，否则就等待
        if(stdin_input[0] == *(char*)arg)
        {
            printf("红玫瑰离开了\n");
            result->p = strdup("红玫瑰去了纽约\n");
            result->len = strlen(result->p);
            free(stdin_input);
            pthread_exit((void*)result);

        }
        else{
            printf("红玫瑰还在等你\n");
        }
        
        
    }
}
void* white_pthread(void* arg)
{
    Result* result = malloc(sizeof(Result));           //堆上申请结构体，用于pthread_exit的返回值
    char *stdin_input = malloc(101);      // 存放标准输入的内容
    while(1)
    {                       
        fgets(stdin_input,100,stdin);     //如果stdin和函数的传参相等就执行红玫瑰离开，否则就等待
        if(stdin_input[0] == *(char*)arg)
        {
            printf("白玫瑰离开了\n");
            result->p = strdup("白玫瑰去了纽约\n");
            result->len = strlen(result->p);
            free(stdin_input);
            pthread_exit((void*)result);        //线程exit(终止方式)
        }
        else{
            printf("白玫瑰还在等你\n");
        }
        
        
    }
    
}
int main()
{
    Result* red_result = NULL;
    Result* white_result = NULL;  //接受两个线程的退出函数的返回值

    pthread_t thread_red;
    pthread_t thread_white;  //线程号
    char white = 'r';
    char red = 'w';   //线程执行的函数的传参
    pthread_create(&thread_red,NULL,red_pthread,&red); 
    pthread_create(&thread_white,NULL,white_pthread,&white);   //创建线程

    pthread_join(thread_red,(void**)&red_result);   //&(void*)red_result是错误的
    printf("红玫瑰的结局是：%s",red_result->p);      //cast的结果是一个值,不是可取地址的变量,因此&报错
    free(red_result->p);
    free(red_result);

    pthread_join(thread_red,(void**)&white_result);   
    printf("白玫瑰的结局是：%s",white_result->p);
    free(white_result->p);
    free(white_result);

    return 0;
}
// #include <pthread.h>
// #include <stdio.h>
// #include <stdlib.h>
// #include <unistd.h>
// #include <math.h>
// #include <string.h>
// //定义结果结构体
// typedef struct Result
// {
// char *p;
// int len;
// } Result;
// /**
// * 红玫瑰
// *
// * void *argv: 指针，可以传递的参数 这里用一个字符表示她的代号
// * return: void* 结果结构体指针 返回结局
// */
// #include <pthread.h>
// #include <stdio.h>
// #include <stdlib.h>
// #include <unistd.h>
// #include <math.h>
// #include <string.h>
// //定义结果结构体
// typedef struct Result
//     {
//     char *p;
//     int len;
// } Result;
// void *red_thread(void *argv)
// {
//     Result *result = malloc(sizeof(Result));
//     char code = *((char *)argv);
//     // 存放回信
//     char *ans = malloc(101);
//     while (1)
//     {
//         fgets(ans,100,stdin);
//         if (ans[0]==code)
//         {
//         //接收到了对应的信息
//             free(ans);
//             printf("红玫瑰离开了!\n");
//             char *redAns = strdup("红玫瑰独自去了纽约.\n");
//             result->p = redAns;
//             result->len = strlen(redAns);
//             // 结束线程 输出返回值
//             pthread_exit((void *)result);
//         }else
//         {
//         printf("红玫瑰还在等你!\n");
//         }
//     }
// }
// /**
// * 白玫瑰
// *
// * void *argv: 指针，可以传递的参数 这里用一个字符表示她的代号
// * return: void* 结果结构体指针 返回结局
// */
// void *white_thread(void *argv)
// {
//     Result *result = malloc(sizeof(Result));
//     char code = *((char *)argv);
//     // 存放回信
//     char *ans = malloc(101);
//     while (1)
//     {
//         fgets(ans,100,stdin);
//         if (ans[0]==code)
//         {
//         //接收到了对应的信息
//         free(ans);
//         printf("白玫瑰离开了!\n");
//         char *redAns = strdup("白玫瑰独自去了伦敦.\n");
//         result->p = redAns;
//         result->len = strlen(redAns);
//         // 结束线程 输出返回值
//         pthread_exit((void *)result);
//         }else
//         {
//         printf("白玫瑰还在等你!\n");
//         }
//     }
// }
// int main()
// {
//     pthread_t pid_red;
//     pthread_t pid_white;
//     char red_code='r';
//     char white_code='w';
//     Result *red_result = NULL;
//     Result *white_result = NULL;
//     // 创建红玫瑰线程
//     pthread_create(&pid_red, NULL, red_thread, &red_code);
//     // 创建白玫瑰线程
//     pthread_create(&pid_white, NULL, white_thread, &white_code);
//     // 获取红玫瑰结果
//     pthread_join(pid_red, (void **)&red_result);
//     printf("红玫瑰故事结局:%s\n",red_result->p);
//     // 释放内存
//     free(red_result->p);
//     free(red_result);
//     // 获取求素数结果
//     pthread_join(pid_white, (void **)&white_result);
//     printf("白玫瑰故事结局:%s\n",white_result->p);
//     // 释放内存
//     free(white_result->p);
//     free(white_result);
//     return 0;
// }