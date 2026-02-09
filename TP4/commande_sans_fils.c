#include <stdio.h>
#include "csapp.h"
#define MAX 10

int main(void) {
    char *argv[MAX];
    int fd1 = Open("toto", O_CREAT | O_WRONLY, 0644);
    dup2(fd1, 1);
    argv[0] = "ls"; argv[1] = "-l"; argv[2] =  NULL;
    execv("/bin/ls", argv);
    exit(0);
}