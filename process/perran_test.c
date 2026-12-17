#include<stdio.h>
int main(int argc, char const *argv[])
{
    fopen("gaige.txt","r");
    perror("fopen");
    return 0;
}
