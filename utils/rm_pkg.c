#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "witch.h"

extern int rm_pkg(char *name)
{

    char manifest_path[256];
    snprintf(manifest_path, sizeof(manifest_path), "%s/%s", DB, name);

    FILE *file = fopen(manifest_path, "r");
    if(file == NULL){
        fprintf(stderr, "%s: package not installed\n", name);
        return -1;
    }
    static char *paths[1 << 16]; //2^16 or 16kb
    int count = 0;
    char line[1024];

    while (count < (1 << 16) && fgets(line, sizeof(line), file) != NULL){
        line[strcspn(line, "\n")] = '\0';
        paths[count++] = strdup(line);
    }
    fclose(file);

    for(int i = (count -1); i >= 0; i--){
        printf("Removing: %s\n", paths[i]);
        remove(paths[i]);
        free(paths[i]);
    }
    unlink(manifest_path);


    return 0;
}
