#include <sys/stat.h>

typedef struct {
    char name[64];
    char author[64];
    char version[32];
    char source[512];
    char depends[512];
} pkg;

extern int depends_size; /* declared in witch.c */

// Functions
extern int run(char *dir, char *argv[]);
extern int fpkg(char *url, char *dir);
extern int bpkg(pkg *package);

static void read_line(FILE *file, char *buffer, int size);
extern int lpkg(char *name, pkg *package); //lpkg is found in read_line.c

extern int cpfile(char *from, char *to, mode_t mode);
extern int cplink(char *from, char *to); // found in cpfile.c

static int inst_tree(char *staging, char *path, FILE *manifest);
extern int inst_file(pkg *package); // found in inst_tree.c

extern int rm_pkg(char *name);

extern int author(char *name, pkg *package);

#define PORTS "/usr/ports"
#define WORK "/tmp/witch"
#define DB "/var/lib/witch"
