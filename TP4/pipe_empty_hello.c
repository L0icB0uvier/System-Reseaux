#include <stdio.h>
#include "csapp.h"
#define BUFSIZE 10
int main(void) {
  char bufin[BUFSIZE] = "empty";
  char bufout[BUFSIZE] = "hello";
  int bytesin, bytesout;
  pid_t childpid;
  int fd[2];
    
  pipe(fd);
  bytesin = strlen(bufin);
  childpid = Fork();
  if (childpid  != 0) {           /* pere */
    Close(fd[0]);
    bytesout = write(fd[1], bufout, strlen(bufout)+1);
    printf("[%d]: write %d bytes, send %s to my child\n", getpid(), bytesout, bufout);
    bytesout = write(fd[1], "Coucou", strlen("Coucou")+1);
    printf("[%d]: write %d bytes, send %s to my child\n", getpid(), bytesout, "Coucou");
  } else {                       /* fils */
    Close(fd[1]); 
    bytesin = read(fd[0], bufin, BUFSIZE);
    printf("[%d]: read %d bytes, my bufin is {%s} \n", getpid(), bytesin, bufin);

    bytesin = read(fd[0], bufin, BUFSIZE);
    printf("[%d]: read %d bytes, my bufin is {%s} \n", getpid(), bytesin, bufin);
  }  
  exit(0);
}