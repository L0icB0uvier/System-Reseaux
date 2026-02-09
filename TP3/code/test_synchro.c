#include "csapp.h"

#define MAX 100000
#define NB_PROC 100

double TAB[MAX];

void handler(int sig) {
    pid_t pid;
    while ((pid = waitpid(-1, NULL, WNOHANG|WUNTRACED)) > 0) {
        printf("Handler reaped child %d\n", (int)pid);
        for (int i = 0; i <MAX; i++) {
            TAB[i]++;   
        }
    }         
    return;
}

void handler_SIGINT(int sig) {
    printf("\n");
    for (int i = 0; i <MAX; i++)
        printf("%3.0f|",TAB[i]); 
    printf("\n FIN ......................................\n") ;   
    exit(0);    
}

void handler_SIGUSR1(int sig) {
    printf("\n SOUSTRACTION ......................................\n") ;   

    for (int i = 0; i <MAX; i++) {
        TAB[i]--; 
    }
}

int main() {
    int i;

    for (int i = 0; i <MAX; i++)
        TAB[i]=0;

    Signal(SIGCHLD, handler);
    Signal(SIGINT, handler_SIGINT);
    Signal(SIGUSR1, handler_SIGUSR1);

    /* parent creates children */
    for (i = 0; i < NB_PROC; i++) {
        if (Fork() == 0) {
            printf("Hello from child %d\n", (int)getpid());
            sleep(1);
            exit(0);
        }
    }

    while(1) {
        Kill(getpid(), SIGUSR1);
        sleep(1);
    }

    exit(0);
}
