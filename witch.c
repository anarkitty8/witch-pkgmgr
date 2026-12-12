#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

#include "utils/witch.h"


int build_loop(char *name, pkg package)
{

    char manifest_path[1024];
    snprintf(manifest_path, sizeof(manifest_path), "%s/%s", DB, package.depends);
    FILE *file = fopen(manifest_path, "r");


    if(lpkg(name, &package) < 0){
        fprintf(stderr, "%s: no such package\n", package.name);
        return 1;
    }

    if (package.depends != NULL && file == NULL){
        int status;
        pid_t pid = fork();
        if (pid <  0) return -1;

        if(pid == 0){
            pkg package2;
            lpkg(package.depends, &package2);
            build_loop(package.depends, package2);
        }
        waitpid(pid, &status, 0);
    }

    char final_path[1024];
    snprintf(final_path, sizeof(final_path), "%s/%s", DB, name);
    FILE *file2 = fopen(final_path, "r");

    if(file2 != NULL){
        fprintf(stderr, "%s: package installed\n", name);
        fclose(file2);
        return 0;
    }

    printf("====> building %s %s\n", name, package.version);
    if(bpkg(&package) != 0){
        fprintf(stderr, "%s: build failed\n", package.name);
        return 1;
    }
    printf("====> installing %s %s\n", name, package.version);
    if(inst_file(&package) != 0){
        return 1;
    }
    fclose(file);
    return 0;
}



int main(int argc, char **argv)
{
    pkg package;
    if (argc != 3 || strcmp(argv[1], "install") != 0) {
        if (argc == 3 && strcmp(argv[1], "author") == 0){
            return author(argv[2], &package);
        }
        if (argc == 3 && strcmp(argv[1], "remove") == 0){
            return rm_pkg(argv[2]) == 0 ? 0 : 1;
        }
        fprintf(stderr, "usage: fetch install|remove|author <package> \n");
        return 1;
    }


    if(lpkg(argv[2], &package) < 0){
        fprintf(stderr, "%s: no such package\n", package.name);
        return 1;
    }

    build_loop(argv[2], package);

    return 0;
}
