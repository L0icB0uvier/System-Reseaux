#include "csapp.h"
#define BUFSIZE 100

// mycopy - uses read/write to copy file fd to stdout
void mycopy(int fd)
{
  void *bufp;
  ssize_t n,q;
    
  // Allocate buffer to read the file contents
  // Can be even simpler, byte per byte
  bufp = Malloc(BUFSIZE);

  // Read the data from the file and store it in the buffer 
  while ((n = Read(fd, bufp, BUFSIZE)) == BUFSIZE) {
        
    // Write 'size' bytes from buffer bufp to file descriptor #1 (=stdout)
    q = Write(1, bufp, BUFSIZE);
    if (q != BUFSIZE) {
      printf("Could not write as many bytes as expected!\n");
      exit(-1);
    }
  }
  if (n>0) Write(1, bufp, n);
  return;
}

// mycopy driver
int main(int argc, char **argv) 
{
  //struct stat stat;
  int fd;

  // check for required command line argument
  if (argc != 2) {
    printf("usage: %s <filename>\n", argv[0]);
    exit(0);
  }
    
  // open the file (name provided as parameter of main)
  fd = Open(argv[1], O_RDONLY, 0);
  mycopy(fd);
  exit(0);
}
