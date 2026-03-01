#include "csapp.h"

void sigintHandler(int sig){
    Fputs("Received SIGINT\n", stdout);
    exit(0);
}

void sigusr1Handler(int sig){
    Fputs("Received SIGUSR1\n", stdout);
}

int main(int argc, char const *argv[])
{
    Signal(SIGINT, sigintHandler);
    Signal(SIGUSR1, sigusr1Handler);

    sigset_t mask, prev, pending;

    Sigemptyset(&mask);
    Sigaddset(&mask, SIGINT);
    Sigaddset(&mask, SIGUSR1);

    Sigprocmask(SIG_BLOCK, &mask, &prev);

    kill(0, SIGUSR1);
    kill(0, SIGINT);

    if(sigpending(&pending) < 0){
       perror("Erreur Sigpending\n");
    }

    if(Sigismember(&pending, SIGINT)){
        printf("SIGINT pending\n");
    }

    if(Sigismember(&pending, SIGUSR1)){
        printf("SIGUSR1 pending\n");
    }

    sleep(1);
    Sigprocmask(SIG_SETMASK, &prev, NULL);

    while (1){}
    
    return 0;
}
