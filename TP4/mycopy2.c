#include "csapp.h"

// mycopy - uses read/write to copy file fd to stdout
void mycopy(int fd, int size) 
{
    void *bufp;
    ssize_t n;
    
    // Allocate buffer to read the file contents
    bufp = Malloc(size);

    // Read the data from the file and store it in the buffer 
    n = Read(fd, bufp, size);
    if (n != size) {
        printf("Could not read as many bytes as expected!\n");
        exit(-1);
    }
    
    // Write 'size' bytes from buffer bufp to file descriptor #1 (=stdout)
    n = Write(1, bufp, size);
    if (n != size) {
        printf("Could not write as many bytes as expected!\n");
        exit(-1);
    }
    return;
}

// mycopy driver
int main(int argc, char **argv) 
{
    struct stat stat;
    int fd;

    // check for required command line argument
    if (argc != 2) {
        printf("usage: %s <filename>\n", argv[0]);
        exit(0);
    }
    
    // open the file (name provided as parameter of main)
    fd = Open(argv[1], O_RDONLY, 0);
    // get file metadata in stat struct
    // stat.st_size is the size (number of bytes) of the file
    fstat(fd, &stat);
    mycopy(fd, stat.st_size);
    exit(0);
}
