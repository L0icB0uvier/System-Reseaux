#include <stdio.h>
#include "csapp.h"

#define BUFFSIZE 128
#define LINESIZE 256

int main(int argc, char const *argv[])
{
    int fd[2];
    pid_t childpid;
    pipe(fd);
    char buffer[BUFFSIZE];
    ssize_t n;

    int *status;

    childpid = Fork();
    if(childpid != 0){ // Père
        
        childpid = Fork();
        if(childpid != 0){ // Père
            Close(fd[0]);
            Close(fd[1]);
            while(waitpid(-1, status, 0) >= 0){}
        }
        else{ // Fils 2
            Close(fd[1]);
            
            while ((n = read(fd[0], buffer, BUFFSIZE)) > 0)
            {
                printf("Recu ligne dans le fils 2: %ld caractères - %s\n", n, buffer);
            }
            fprintf(stderr, "Fils 2 termine.\n");
            Close(fd[0]);

        }
    }

    else{   // Fils 1
        Close(fd[0]);

        while ((n = read(STDIN_FILENO, buffer, BUFFSIZE)) > 0)
        {
            size_t lineIndex = 0;
            char lineBuffer[LINESIZE];
            for(int i = 0; i < n; i++){
                if(buffer[i] == '\n'){
                    lineBuffer[lineIndex] = '\0';
                    n = write(fd[1], lineBuffer, lineIndex + 1);
                    fprintf(stderr, "Ecriture ligne dans le fils 1: %ld caractères - %s\n", n, lineBuffer);
                    //memset(lineBuffer, 0, LINESIZE);
                    lineIndex = 0;
                }
                else{
                    if(lineIndex < LINESIZE -1){
                        lineBuffer[lineIndex++] = buffer[i];
                    }
                }
            }
        }

        Close(fd[1]);
        fprintf(stderr, "Fils 1 termine.\n");
    }

    return 0;
}
