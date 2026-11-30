#include<stdio.h>

int main()
{
    // unsigned long int ino = 1;
    // int count_ino = 0;
    // if (!ino) {
    //     count_ino = 1;
    // }
    // while (ino > 0) {
    //     ino /= 10;
    //     count_ino++;
    // }
    // printf("%d\n",count_ino);
    unsigned long int ino = 1;
    int count_ino = 1;
    
    while (ino >= 10) {
        ino /= 10;
        count_ino++;
    }
    printf("%d\n", count_ino);
    return 0;
}