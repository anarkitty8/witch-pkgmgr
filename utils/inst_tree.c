#include <stdio.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>

#include "witch.h"

static int inst_tree(char *staging, char *path, FILE *manifest)
{
    char dir_path[1024];

    snprintf(dir_path, sizeof(dir_path), "%s%s", staging, path);
    DIR *dir = opendir(dir_path);
    if(dir == NULL) return -1;

    struct dirent *entry;
    int result = 0;
    while (result == 0 && (entry = readdir(dir)) != NULL){
        if(strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;

        char dest[1024];
        char from[2048];
        // /usr/bin/PACKAGENAME
        snprintf(dest, sizeof(dest), "%s/%s", path, entry->d_name);
        // /tmp/fetch/PACKAGEDIR/pkg/usr/bin/PACKAGENAME
        snprintf(from, sizeof(from), "%s%s", staging, dest);

        struct stat info;
        if(lstat(from, &info) < 0){
            result = -1;
            break;
        }
        fprintf(manifest, "%s\n", dest);
        if(S_ISDIR(info.st_mode)){
            mkdir(dest, info.st_mode); //makes directory in same mode in /usr/bin as in /tmp/fetch/PNAME/pkg/usr/bin
            result=inst_tree(staging, dest, manifest);
        } else if (S_ISLNK(info.st_mode)){
            result = cplink(from, dest);
        } else {
            result = cpfile(from, dest, info.st_mode);
        }
        if(result < 0){
            perror(dest);
        }
    }
    closedir(dir);


    return result;
}


extern int inst_file(pkg *package)
{

    char pkg_dir[256];
    char manifest_path[256];
    // /tmp/fetch/NAME/pkg
    snprintf(pkg_dir, sizeof(pkg_dir), "%s/%s/pkg", WORK, package->name);
    // /var/lib/fetch/NAME
    snprintf(manifest_path, sizeof(manifest_path), "%s/%s", DB, package->name);
    mkdir(DB, 0755);
    FILE *manifest = fopen(manifest_path, "w");

    if (manifest == NULL){
        perror(manifest_path);
        return -1;
    }
    int result = inst_tree(pkg_dir, "", manifest);
    fclose(manifest);


    return result;
}
