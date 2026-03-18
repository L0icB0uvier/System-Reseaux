#include <stdio.h>
#include "csapp.h"

void handler(int sig){
    printf("Signal reçu: %d\n", sig);
}

int main(int argc, char const *argv[])
{
    Signal(SIGINT, handler);
    Signal(SIGSTOP, handler);

    pause();
    
    return 0;
}
