#include "csapp.h"

int main(int argc, char const *argv[])
{
    int fd = Open("loic.txt", O_WRONLY | O_CREAT, S_IRWXO);
    dup2(fd, 1);
    execlp("ls", "ls", "-l", NULL);
    return 0;
}
