#include <stdio.h>
#include <stdlib.h>

#define MAX_FILE_BYTES (32L * 64L * 128L)
static char *read_file(const char *path,size_t *size_out){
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
static void print_preview(const char *data, size_t size)
{
    size_t limit = 300;
    size_t show = (size < limit) ? size : limit;
    printf("---- 开头 %zu 字节 ----\n", show);
    if (show == 0) {
        printf("(空文件)\n");
        return;
    }
    fwrite(data, 1, show, stdout);
    if (show < size) {
        printf("\n... 还有 %zu 字节未显示\n", size - show);
    } else {
        printf("\n");
    }
}
int main(int argc, char **argv)
{
    int i;
    int failures = 0;
    if (argc < 2) {
        fprintf(stderr, "用法: %s 文件 [文件 ...]\n", argv[0]);
        return 2;
    }
    for (i = 1; i < argc; i++) {
        size_t size = 0;
        char *data = read_file(argv[i], &size);
        if (data == NULL) {
            failures++;
            continue;
        }
        printf("文件 : %s\n", argv[i]);
        printf("大小 : %zu 字节\n", size);
        print_preview(data, size);
        printf("\n");
        free(data);
    }
    return (failures == 0) ? 0 : 1;
}