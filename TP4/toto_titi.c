#include "csapp.h"

int main(){
        int fd1, fd2;
        fd1 = Open("toto.txt", O_RDONLY, 0);
        Close(fd1);
        fd2= Open("titi.txt", O_RDONLY, 0);
        printf("fd2 = %d\n", fd2);
        exit(0);
}