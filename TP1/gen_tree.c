#include "csapp.h"

int main(int argc, char const *argv[])
{
    int pid;
    printf("Père - PID: %d - PPID: %d\n", getpid(), getppid());

    if ((pid = Fork()) == 0){
        printf("\tFils 1 - PID: %d - PPID: %d\n", getpid(), getppid());
        if ((pid = Fork()) == 0){
            printf("\t\tPetit fils 1- PID: %d - PPID: %d\n", getpid(), getppid());
        }
        else{
            if ((pid = Fork()) == 0){
                printf("\t\tPetit fils 2 - PID: %d - PPID: %d\n", getpid(), getppid());
            }
        }
    }
    else{
        if ((pid = Fork()) == 0){
            printf("\tFils 2 - PID: %d - PPID: %d\n", getpid(), getppid());
        }
        else{
            if ((pid = Fork()) == 0){
                printf("\tFils 3 - PID: %d - PPID: %d\n", getpid(), getppid());
            }
        }
    }
    
    return 0;
}
