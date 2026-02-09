#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <time.h>
#include "csapp.h"

int main(int argc, char const *argv[])
{
    const char *file_name = argv[1];
    struct stat statbuff;

    if(stat(file_name, &statbuff) == -1){
        printf("Erreur lors de la récupération des stats du fichier %s", argv[1]);
    }

    char *fileType = S_ISREG(statbuff.st_mode)? "regular" : S_ISDIR(statbuff.st_mode)? "directory" : "other";
    char permissions_owner[2];
    permissions_owner[0] = S_IRUSR & statbuff.st_mode ? 'r' : '-';
    permissions_owner[1] = S_IWUSR & statbuff.st_mode ? 'w' : '-';

    printf("%s %s %s %s", file_name, fileType, permissions_owner, ctime(&statbuff.st_atime));

    return 0;
}
