#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>

int is_executable(const char *dir, const char *prog)
{
    printf("Hello");
    char path[1024];
    snprintf(path, sizeof(path), "%s/%s", dir, prog);
    int is_executable = access(path, X_OK) == 0;
    printf("Est executable: %d", is_executable);
    return is_executable;
}

int main(int argc, char  *argv[])
{
    if(argc < 2){
        printf("Pas assez d'arguments.\n");
        exit(1);
    }

    char* path_env = getenv("PATH");
    printf("Prog: %s\n", argv[1]);

    char *paths = strdup(path_env);
    if (!paths) return 1;

    char *dir;
    char *save = paths;

    while ((dir = strsep(&save, ":")) != NULL) {
        if (*dir){
            printf("%s\n", dir);
            int is_ex = is_executable(dir, argv[1]);
            printf("Is Ex: %d", is_ex);
            if(is_ex == 0){
                printf("Chemin de l'exécutable: %S%S", dir, argv[1]);
                break;
            }
        }
    }
    execvp(argv[1], &argv[1]);
    free(paths);
    return 0;
}
