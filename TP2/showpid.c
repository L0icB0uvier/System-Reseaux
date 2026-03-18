#include <stdio.h>
#include<unistd.h>

int main(int argc, char const *argv[], char *envp[])
{
    printf("PID: %d\n", getpid());
    printf("Variables d'environnement: \n");
    int i = 0;
    while (envp[i] != NULL){
        printf("\t%s\n", envp[i]);
        i++;
    }

    return 0;
}
