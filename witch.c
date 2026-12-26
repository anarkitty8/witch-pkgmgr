#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

#include "utils/witch.h"

int depends_size = 0;

char **split_depends(char *line) {
    int bufsize = 64;
    int position = 0;
    char **tokens = malloc(bufsize * sizeof(char*));
    char *token;

    if (!tokens) {
        fprintf(stderr, "depends: allocation error\n");
        exit(EXIT_FAILURE);
    }

    token = strtok(line, " ,\t\r\n\a");
    while (token != NULL) {
        tokens[position] = token;
        position++;

        if (position >= bufsize) {
            bufsize += 64;
            tokens = realloc(tokens, bufsize * sizeof(char*));
            if (!tokens) {
                fprintf(stderr, "depends: allocation error\n");
                exit(EXIT_FAILURE);
            }
        }
        token = strtok(NULL, " ,\t\r\n\a");
    }
    tokens[position] = NULL;
    depends_size = position;
    return tokens;
}


int build_loop(char *name, pkg package)
{
    int result = 0;
    char final_path[1024];
    snprintf(final_path, sizeof(final_path), "%s/%s", DB, name);
    FILE *file2 = fopen(final_path, "r");

    if(file2 != NULL){
        fprintf(stderr, "%s: package installed\n", name);
        fclose(file2);
        return 0;
    }

    if(lpkg(package.name, &package) < 0){
        fprintf(stderr, "%s: no such package\n", package.name);
        return 1;
    }

    if (strcmp(package.depends, "" ) != 0){
        char **depends = split_depends(package.depends);

        for(int i = 0; i < depends_size; i++){

            printf("Depends[%d]: %s\n", i, depends[i]);

            //item = depends[i];

            char manifest_path[1024];
            snprintf(manifest_path, sizeof(manifest_path), "%s/%s", DB, depends[i]);
            FILE *file = fopen(manifest_path, "r");

            if(file == NULL){
                int status;
                pid_t pid = fork();
                if (pid <  0) return -1;

                if(pid == 0){
                    pkg package2;
                    lpkg(depends[i], &package2);
                    build_loop(depends[i], package2);
                    _exit(0);
		   
                }
                waitpid(pid, &status, 0);
		return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
            }
            if(file!= NULL){
                fclose(file);
            }
            continue;
        }
        free(depends);
    }

    if(lpkg(name, &package) < 0){
        fprintf(stderr, "%s: no such package\n", package.name);
        return 1;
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
        fprintf(stderr, "usage: witch install|remove|author <package> \n");
        return 1;
    }


    if(lpkg(argv[2], &package) < 0){
        fprintf(stderr, "%s: no such package\n", argv[2]);
        return 1;
    }

    build_loop(package.name, package);


    return 0;
}
