#ifndef LOADER_H
#define LOADER_H
#include <stddef.h>
char *read_file(const char *path, size_t *size_out);

typedef struct {
    int id;
    char path[256];
    char category[32];
    char *text;
    size_t length;
} Document;


int load_collection(const char *manifest_path, Document docs[], int max_docs);

#endif
