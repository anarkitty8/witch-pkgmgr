#include <stdio.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#include "witch.h"

extern int cpfile(char *from, char *to, mode_t mode)
{

    int input = open(from, O_RDONLY);//open src directory in read only
    if(input < 0) return -1;

    unlink(to);
    int output = open(to, O_WRONLY | O_CREAT, mode);
    if(output < 0){
        close(input);
        return -1;
    }

    char buffer[64 * 1024];
    ssize_t count;
    while ((count = read(input, buffer, sizeof(buffer))) > 0){
        if (write(output, buffer, count) != count){
            count = -1;
            break;
        }
    }
    fchmod(output, mode);
    close(input);
    close(output);


    return count < 0 ? -1 : 0;
}


extern int cplink(char *from, char *to)
{

    char target[1024];
    ssize_t length = readlink(from, target, sizeof(target) - 1); //returns length of link
    if(length < 0) return -1;

    target[length] = '\0'; //this is why we returned 1 less than size of target
    unlink(to);


    return symlink(target, to);
}
