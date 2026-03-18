#include "csapp.h"

#define INPUT_FILE "./q2.txt"
#define TAILLE_BUFFER 16

int main(int argc, char const *argv[])
{
    int fdin;
    fdin = Open(INPUT_FILE, O_RDONLY, 0);
    rio_t rio;
    char buf[TAILLE_BUFFER];
    Rio_readinitb(&rio, fdin);
    
    Rio_readlineb(&rio, buf, TAILLE_BUFFER);
    printf("Lecture ligne: %s\n", buf);
    
    Rio_readnb(&rio, buf, 3);
    printf("Lecture 3 octets: ");
    for(int i = 0; i < 3; i++){
        putchar(buf[i]);
    }
    printf("\n");
    printf("Buffer: %s\n", buf);
    
    int n = Rio_readn(fdin, buf, 6);
    printf("Lecture %d octets: ", n);
    for(int i = 0; i < 6; i++){
        putchar(buf[i]);
    }
    printf("\n");
    printf("Buffer: %s\n", buf);

    return 0;
}
