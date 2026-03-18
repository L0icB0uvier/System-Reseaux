#include "csapp.h"
#define LONGUEUR 5

int main(int argc, char const *argv[])
{
    int pid, i;
    for (i = 0; i < LONGUEUR; i++)
    {
        if((pid = Fork()) == 0){
            printf("Processus enfant tué: %d\n", getpid());
            exit(0);
        }
    }
    
    return 0;
}
