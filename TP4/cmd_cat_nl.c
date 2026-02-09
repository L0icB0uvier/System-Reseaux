#include <stdio.h>
#include "csapp.h"

int main(int argc, char const *argv[])
{
    pid_t pid;
    int fd[2];

    if(pipe(fd) == -1){
        printf("Erreur lors de la création du tube \n");
        exit(0);
    }

    pid = Fork();
    if(pid > 0){ // Père
        Close(fd[0]);
        dup2(fd[1], 1);
        close(fd[1]);
        execlp("cat", "cat", NULL);
    }

    else{ // Fils
        Close(fd[1]);
        dup2(fd[0], 0);
        close(fd[0]);
        execlp("nl", "nl", NULL);
    }

    return 0;
}
