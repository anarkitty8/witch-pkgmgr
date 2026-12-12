#include <stdio.h>

#include "witch.h"

extern int author(char *name, pkg *package)
{

    int result = lpkg(name, package);
    if (result < 0){
        fprintf(stderr, "%s: package not found\n", name);
        return -1;
    }
    printf("%s Author: %s\n", name, package->author);
    return 0;

}
