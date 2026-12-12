#include <stdio.h>

#include "witch.h"

extern int fpkg(char *url, char *dir){
    char *argv[] = {"curl", "-fL", "-#", "-O", url, NULL};
    return run(dir, argv);
}
