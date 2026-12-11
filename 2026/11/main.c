#include "hashmap.h"
#include <fcntl.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

static char input[] = "input";
enum type {
    BETWEEN,
    OFFSET,
    ORIGIN,

};
int main() {
    int fd = open(input, O_RDONLY);
    if (fd == -1) {
        printf("Failed to open file %s\n", input);
        return 1;
    }
    struct stat st;
    if (fstat(fd, &st) == -1) {
        printf("Failed to stat file %s\n", input);
        close(fd);
        return 1;
    }
    uint64_t len = (uint64_t)st.st_size;
    char *mapped = NULL;
    if (len > 0) {
        mapped = mmap(NULL, len, PROT_READ, MAP_PRIVATE, fd, 0);
        if (mapped == MAP_FAILED) {
            printf("Failed to mmap file %s\n", input);
            close(fd);
            return 1;
        }
    }
    close(fd);

    uint64_t line;
    uint64_t offset = 0;
    // printf("len = %d\n", len);
    int64_t acc = 2026;
    char *end = mapped + len;
    char *ptr = mapped;
    while (ptr < end - 2) {
        char a[32], b[32], c[32];
        int64_t v1, v2;

        if (*ptr == '\n') {
            line += 1;
            ptr += 1;
            if (sscanf(ptr, "acc = acc + %ld if acc < %ld", &v1, &v2) == 2) {
                // printf("case 1 %s", ptr);
                if (acc < v2) {
                    acc = acc + v1;
                }
            } else if (sscanf(ptr, "acc = %ld - acc if acc < %ld", &v1, &v2) == 2) {
                // printf("case 10 %s", ptr);
                if (acc < v2) {
                    acc = v1 - acc;
                }
            } else if (sscanf(ptr, "acc = acc + %ld if acc < %ld", &v1, &v2) == 2) {
                // printf("case 11 %s", ptr);
                if (acc < v2) {
                    acc = acc + v1;
                }
            } else if (sscanf(ptr, "acc = %ld - acc if acc < %ld", &v1, &v2) == 2) {
                // printf("case 12 %s", ptr);
                if (acc < v2) {
                    acc = v1 + acc;
                }
            } else if (sscanf(ptr, "acc = %ld - acc if acc > %ld", &v1, &v2) == 2) {
                // printf("case 3 %s", ptr);
                if (acc > v2) {
                    acc = v1 - acc;
                }
            } else if (sscanf(ptr, "acc = %ld - acc", &v1) == 1) {
                // printf("case 2 %s", ptr);
                acc = v1 - acc;
            } else if (sscanf(ptr, "acc = acc - %ld if acc > %ld", &v1, &v2) == 2) {
                // printf("case 9 %s", ptr);
                if (acc > v2) {
                    acc = acc - v1;
                }
            } else if (sscanf(ptr, "acc = acc + %ld if acc > %ld", &v1, &v2) == 2) {
                // printf("case 8 %s", ptr);
                if (acc > v2) {
                    acc = acc + v1;
                }
            } else if (sscanf(ptr, "acc = acc + %ld", &v1) == 1) {
                // printf("case 4 %s", ptr);
                acc = acc + v1;
            } else if (sscanf(ptr, "acc = acc + %ld if acc > %ld", &v1, &v2) == 2) {
                // printf("case 5 %s", ptr);
                if (acc > v2) {
                    acc = acc + v1;
                }
            } else if (sscanf(ptr, "acc = %ld - acc if acc > %ld", &v1, &v2) == 2) {
                // printf("case 7 %s", ptr);
                if (acc > v2) {
                    acc = v1 - acc;
                }
            } else if (sscanf(ptr, "acc = %ld - acc", &v1) == 1) {
                // printf("case 6 %s", ptr);
                acc = v1 - acc;
            } else if (sscanf(ptr, "acc = acc + %ld", &v1) == 1) {
                // printf("case 13 %s", ptr);
                acc = acc + v1;
            }
        }
        ptr += 1;
    }
    // printf("%ld acc\n", acc);
    if (mapped != NULL) {
        munmap(mapped, len);
    }
}
