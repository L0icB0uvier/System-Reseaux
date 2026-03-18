#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>

int main(int argc, char const *argv[])
{
    if(argc < 3){
        printf("Nombre d'arguments incorrecte. Merci d'en passer 3.\n");
        exit(0);
    }

    putenv("LANG=en_US");
    putenv("MANPAGER=less -X");
    execl("/usr/bin/man", "manbis", argv[1], argv[2], NULL);
    pause();
    
    return 0;
}