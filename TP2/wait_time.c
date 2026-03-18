#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <time.h>
#include "csapp.h"

struct timespec debut, fin;

void printTimeWaited() {
    clock_gettime(CLOCK_MONOTONIC, &fin);
    double temps =
        (fin.tv_sec - debut.tv_sec) +
        (fin.tv_nsec - debut.tv_nsec) / 1e9;

    printf("A attendu %.3f secondes\n", temps);
}

void handler(int sig){
    printTimeWaited();
    exit(1);
}

int main(int argc, char const *argv[])
{
    if(argc != 2){
        printf("Mauvais nombre d'arguments\n");
        return 1;
    }

    int nbSec = atoi(argv[1]);

    clock_gettime(CLOCK_MONOTONIC, &debut);

    Signal(SIGINT, handler);
    sleep(nbSec);
    printTimeWaited();

    return 0;
}
