#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "witch.h"

//from stackoverflow (:
char *last_n(const char *str, size_t n){

    size_t length = strlen(str);
    return (char *)(length < n ? str : str + length - n);

}

extern int bpkg(pkg *package){
    char work_dir[256];
    char src_dir[512];
    char pkg_dir[512];

    snprintf(work_dir, sizeof(work_dir), "%s/%s", WORK, package->name);
    snprintf(src_dir, sizeof(src_dir), "%s/src", work_dir);
    // /tmp/fetch/hello/pkg
    snprintf(pkg_dir, sizeof(pkg_dir), "%s/pkg", work_dir);

    char *clean[] = {"rm", "-rf", work_dir, NULL};
    char *make_dir[] = {"mkdir", "-p", src_dir, pkg_dir, NULL};
    if(run(NULL, clean) != 0 || run(NULL, make_dir) != 0) return -1;

    int git = 1;
    int wheel = 1;
    if (strcmp(last_n(package->source, 4), ".git") == 0){
        char *clone[] = {"git", "clone", package->source, NULL};
        if (run(src_dir, clone) != 0) return -1;
    }
    if(strcmp(last_n(package->source, 4), ".git") != 0 && strcmp(last_n(package->source, 4), ".whl") != 0){
        if(fpkg(package->source, src_dir) != 0) return -1;
        git = 0;
        wheel = 0;
    }

    char *tarball = strrchr(package->source, '/') + 1;
    if(!git && !wheel){
        if(strcmp(last_n(tarball, 6), "tar.gz") == 0 ||strcmp(last_n(tarball, 6), "tar.xz") == 0|| strcmp(last_n(tarball, 6), "tar.lz") == 0 ||
            strcmp(last_n(tarball, 7), "tar.bz2") == 0 || strcmp(last_n(tarball, 4), ".tgz") == 0)
        {
            char *extract[] = {"tar", "-xvf", tarball, NULL};
            if(run(src_dir, extract) != 0) return -1;
        } else if (strcmp(last_n(tarball, 3), "zip") == 0){
            char *extract[] = {"unzip", tarball, NULL};
            if(run(src_dir, extract) != 0) return -1;
        } else{
            fprintf(stderr, "Unsupported Compression type\n");
            return -1;
        }
    }

    char command[512];
    snprintf(command, sizeof(command), "set -e; . %s/%s/Pkgfile; build", PORTS, package->name);
    setenv("SRC", src_dir, 1);
    setenv("PKG", pkg_dir, 1);
    char *script[] = {"sh", "-c", command, NULL};

    return run(src_dir, script);

}
