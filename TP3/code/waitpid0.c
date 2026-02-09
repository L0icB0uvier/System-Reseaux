#include "csapp.h"

int main() {
    pid_t pid;

    pid = waitpid(-1, NULL, WNOHANG);
    printf("The return value of waitpid is %d\n", pid);
    if (pid < 0) unix_error("waitpid error");
    exit(0);
}
