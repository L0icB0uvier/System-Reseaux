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
    char lineBuffer[LINESIZE];
    ssize_t n;
    size_t lineIndex = 0;

    childpid = Fork();
    if(childpid != 0){ // Père
        Close(fd[0]);
        while ((n = read(STDIN_FILENO, buffer, BUFFSIZE)) > 0)
        {
            for(int i = 0; i < n; i++){
                if(buffer[i] == '\n'){
                    write(fd[1], lineBuffer, lineIndex);
                    fprintf(stderr, "Ecriture de ligne dans le tube: %s\n", lineBuffer);
                    lineIndex = 0;
                }
                else{
                    if(lineIndex < LINESIZE -1){
                        lineBuffer[lineIndex++] = buffer[i];
                    }
                }
            }
        }

        fprintf(stderr, "EOF détecté.\n");
    }

    else{   // Files
        Close(fd[1]);
        while ((n = read(fd[0], buffer, BUFFSIZE)) > 0)
        {
            printf("Recu ligne dans le fils : %s\n", buffer);
        }
    }

    return 0;
}
