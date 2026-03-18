#include "csapp.h"
#define N 100

int main()
{
    int status, i;
    pid_t pid[N];

    for (i = 0; i < N; i++) {
        if ((pid[i] = Fork()) == 0) {  /* child */
            sleep(1);
            exit(100+i);
        }
    }

    /* parent waits for all of its children to terminate */
    for(i = 0; i < N; i++){
        waitpid(pid[i], &status, 0);
        if (WIFEXITED(status)) {
            printf("child %ld terminated normally with exit status=%d\n",
                   (long)pid, WEXITSTATUS(status));
        } else {
            printf("child %ld terminated abnormally\n", (long)pid);
        }
    }
    
    if (errno != ECHILD) {
        unix_error("waitpid error");
    }

    exit(0);
}
