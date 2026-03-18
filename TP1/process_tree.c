#include "csapp.h"
#define PROFONDEUR 5

int main(int argc, char const *argv[])
{
    int pid, i;
    for (i = 0; i < PROFONDEUR; i++)
    {
        if((pid = Fork()) > 0){
            printf("Processus parent tué: %d\n", getpid());
            exit(0);
        }
        else{
            printf("Processus enfant crée: %d\n", getpid());
        }
    }
    
    return 0;
}
