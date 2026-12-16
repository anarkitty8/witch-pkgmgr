#include <stdio.h>
#include <string.h>

#include "witch.h"

static void read_line(FILE *file, char *buffer, int size)
{

    buffer[0] = '\0';
    if(fgets(buffer, size, file) != NULL){
        // finds new line and changes to null terminator
        buffer[strcspn(buffer, "\n")] = '\0';
    }

}

extern int lpkg(char *name, pkg *package){
    char command[1024];
    snprintf(
        command,
        sizeof(command),
        ". %s/%s/Pkgfile 2>/dev/null;"
        "echo \"$name\";"
        "echo \"$author\";"
        "echo \"$version\";"
        "echo \"$source\";"
        "echo \"$depends\"",
        PORTS,
        name
    );

    //printf("Command: %s\n", command);

    FILE *pipe = popen(command, "r");
    if(pipe == NULL) return -1;

    read_line(pipe, package->name, sizeof(package->name));
    read_line(pipe, package->author, sizeof(package->author));
    read_line(pipe, package->version, sizeof(package->version));
    read_line(pipe, package->source, sizeof(package->source));
    read_line(pipe, package->depends, sizeof(package->depends));
    pclose(pipe);

    //printf("Package Deps: %s\n", package->depends);
    return package->name[0] == '\0' ? -1 : 0;
}
