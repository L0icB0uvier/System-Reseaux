//
//  tube_simple.c
//  
//

#include <stdio.h>
#include "csapp.h"
#define MAX 10

int main(void) {
    char *argv[MAX];
    int fd1 = Open("toto.txt", O_CREAT | O_WRONLY, 0644);
    dup2(fd1, 1);
    pid_t pid = Fork();
    switch (pid) {
        case -1: //error
            fprintf(stderr, "Erreur lors de la création du fils\n");
            exit(-1);
        case 0: //fils
            
            argv[0] = "ls"; argv[1] = "-l"; argv[2] =  NULL;
            execv("/bin/ls", argv);
            break;
        default:
            Wait(NULL);
            exit(0);
    }

}
