#include "csapp.h"

void handler1(int sig) {
    pid_t pid;
    while ((pid = waitpid(-1, NULL, WNOHANG)) > 0)
    {
        printf("Handler reaped child %d\n", (int)pid);
    }
    
    return;
}

int main() {
    int i, n;
    char buf[MAXBUF];

    Signal(SIGCHLD, handler1);
    /* parent creates children */
    for (i = 0; i < 3; i++) {
        if (Fork() == 0) {
            printf("Hello from child %d\n", (int)getpid());
            Sleep(1);
            exit(0);
        }
    }

    /* parent waits for terminal input and then processes it */
    if ((n = read(STDIN_FILENO, buf, sizeof(buf))) < 0) unix_error("read");
    else printf("Parent processing input...I will just continue without doing nothing.\n");
    exit(0);
}
