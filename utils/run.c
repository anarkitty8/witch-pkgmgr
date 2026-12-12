#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

#include "witch.h"

extern int run(char *dir, char *argv[]){

    int status;
    pid_t pid = fork();
    if (pid <  0) return -1;

    if (pid == 0){ //if in child process
        if (dir != NULL && chdir(dir) < 0){
            perror(dir);
            _exit(127);
        }
        //argv[0] is process, argv is arguments
        execvp(argv[0], argv);
        perror(argv[0]);
        //exec failed, so dont cleanup and exit
        _exit(127);
    }

    waitpid(pid, &status, 0);
    return WIFEXITED(status) ? WEXITSTATUS(status) : -1;

    return 0;
}
