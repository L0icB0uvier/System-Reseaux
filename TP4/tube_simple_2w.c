//
//  tube_simple.c
//  
//

#include <stdio.h>
#include "csapp.h"
#define BUFSIZE 10
int main(void) {
    char bufin[BUFSIZE] = "empty";
    char bufout[BUFSIZE] = "hello";
    int bytesin, bytesout;
    pid_t childpid;
    int tube1[2], tube2[2];
    
    pipe(tube1); pipe(tube2);
    bytesin = strlen(bufin);
    childpid = Fork();
    if (childpid  != 0) {           /* père */
        Close(tube1[0]);
        Close(tube2[1]);
        
        bytesout = write(tube1[1], bufout, strlen(bufout)+1);
        printf("[%d]: J'écris %d bytes, envoie %s à mon fils\n",
                getpid(), bytesout, bufout);
        
        bytesin = read(tube2[0], bufin, BUFSIZE);
        printf("[%d]: Je lis %d bytes, reçu %s de mon fils\n",
               getpid(), bytesin, bufin);
        
    } else {                       /* fils */
        Close(tube1[1]);
        Close(tube2[0]);

        bytesin = read(tube1[0], bufin, BUFSIZE);
        printf("[%d]: lu %d bytes, my bufin est {%s} \n ",
               getpid(), bytesin, bufin);
        
        bytesout = write(tube2[1], bufin, strlen(bufin)+1);
        printf("[%d]: J'écris %d bytes, envoie %s au père\n",
               getpid(), bytesout, bufin);

    }  
    exit(0);
}
