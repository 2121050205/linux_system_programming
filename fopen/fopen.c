#include<stdio.h>

int main()  
{
    char* filename = "io.txt";
    
    FILE* io_file = fopen(filename,"a");

    if(io_file == NULL)
    {
        printf("打开的文件不存在\n");
    }
    else
    {
        printf("打开文件成功\n");
    }

    /*
        extern int fputc (int __c, FILE *__stream)
        int __c: ASCII码对应的char值
        FILE *__stream：打开的文件   
        */
    int res_put = fputc(97,io_file);
    if(res_put == EOF)
    {
        printf("写入文件失败\n");
    }
    else
    {
        printf("写入%c成功\n",res_put);
    }
    
    /*
    int fputs (const char *__restrict __s, FILE *__restrict __stream)
    const char *__restrict __s 写入的字符串
    FILE *__restrict __stream  写入的文件
    */
    int puts_res = fputs("love letter",io_file);
    if (puts_res == EOF)
    {
        printf("写入失败\n");
    }else
    {
        printf("写入成功\n",puts_res);
    }
    
        int res_close = fclose(io_file);
    if(res_close == 0)
    {
        printf("关闭成功\n");
    }
    else
    {
        printf("关闭失败\n");
    }
    return 0;
}  