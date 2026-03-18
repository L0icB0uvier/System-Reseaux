#include "csapp.h"

int main(int argc, char const *argv[])
{
    int pid, status;
   
    if((pid = Fork()) > 0){
        printf("PID père: %d\n", getpid());
        int pid_wait = wait(&status);
        printf("PID wait: %d\n", pid_wait);
        int pid_wait2 = wait(&status);
        printf("PID wait: %d\n", pid_wait2);
    }
    else{
        printf("PID fils: %d\n", getpid());
    }

    return 0;
}
