#include "loader.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_BYTES (32L * 64L * 128L)






int load_collection(const char *manifest_path, Document docs[], int max_docs)
{
    FILE *fp;
    char line[256];
    int count = 0;

    if (manifest_path == NULL || docs == NULL || max_docs <= 0) {
        return -1;
    }

    fp = fopen(manifest_path, "r");
    if (fp == NULL) {
        fprintf(stderr, "load_collection: cannot open '%s'\n", manifest_path);
        return -1;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        size_t len = 0;
        char *text;

        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0') {
            continue;
        }
        if (count >= max_docs) {
            fprintf(stderr, "load_collection: reached limit %d\n", max_docs);
            break;
        }

        text = read_file(line, &len);
        if (text == NULL) {
            fprintf(stderr, "load_collection: skipped '%s'\n", line);
            continue;
        }

        docs[count].id = count;
        strncpy(docs[count].path, line, sizeof(docs[count].path) - 1);
        docs[count].path[sizeof(docs[count].path) - 1] = '\0';
        docs[count].category[0] = '\0';
        docs[count].text = text;
        docs[count].length = len;
        count++;
    }

    fclose(fp);
    return count;
}

char *read_file(const char *path,size_t *size_out){
    FILE *fp ;
    long length ;
    char *data ;
    size_t got ;
    fp = fopen(path, "rb") ;
    if (fp == NULL ){
        fprintf(stderr, "read_file:无法打开 '%s'\n" , path) ;
            return NULL ;

    }
    if (fseek(fp, 0, SEEK_END) != 0) {
        fprintf(stderr, "read_file: 无法定位 '%s' 的末尾\n", path);
        fclose(fp);
        return NULL;
    }
    length = ftell(fp);
    if (length < 0) {
        fprintf(stderr, "read_file: 无法取得 '%s' 的大小\n", path);
        fclose(fp);
        return NULL;
    }
    if (length > MAX_FILE_BYTES) {
        fprintf(stderr, "read_file: '%s' 太大（%ld 字节，上限 %ld）\n",
                path, length, MAX_FILE_BYTES);
        fclose(fp);
        return NULL;
    }
    if (fseek(fp, 0, SEEK_SET) != 0) {
        fprintf(stderr, "read_file: 无法回到 '%s' 的开头\n", path);
        fclose(fp);
        return NULL;
    }
    data = malloc((size_t)length + 1);
    if (data == NULL) {
        fprintf(stderr, "read_file: 内存不足，无法读取 '%s'\n", path);
        fclose(fp);
        return NULL;
    }
    got = fread(data, 1, (size_t)length, fp);
    if (got != (size_t)length && ferror(fp)) {
        fprintf(stderr, "read_file: 读取 '%s' 时出错\n", path);
        free(data);
        fclose(fp);
        return NULL;
    }
    data[got] = '\0';
    fclose(fp);
    *size_out = got;
    return data;
}
