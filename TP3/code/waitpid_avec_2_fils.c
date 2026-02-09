#include "csapp.h"

int main() {
    pid_t pid;

    for (size_t i = 0; i < 2; i++)
    {
        pid = Fork();
        switch (pid) {
        case -1: 
            unix_error("Fork error");
            break;
        case 0:
            printf("Hello from child %d\n", getpid());      
            exit(0);
        } 
    }

    pid = waitpid(-1, NULL, 0);
    printf("The return value of waitpid is %d\n", pid);
    if (pid < 0) unix_error("waitpid error");
    pid = waitpid(-1, NULL, 0);
    printf("The return value of waitpid is %d\n", pid);
    if (pid < 0) unix_error("waitpid error");

    exit(0);  
}
