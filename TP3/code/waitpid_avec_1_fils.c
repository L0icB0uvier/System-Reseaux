#include "csapp.h"

int main() {
    pid_t pid;

    pid = Fork();
    switch (pid) {
        case -1: 
            unix_error("Fork error");
            break;
        case 0:
            printf("Hello from child %d\n", getpid());      
            break;
        default:    
            pid = waitpid(-1, NULL, WNOHANG);
            printf("The return value of waitpid is %d\n", pid);
            if (pid < 0) unix_error("waitpid error");
            break;
    }
    exit(0);  
}
