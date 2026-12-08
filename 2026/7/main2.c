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
struct entry {
    char a[32]; // must be first so struct entry* can be hashed/compared as char*
    struct entry *prev;
    int64_t x, y;
    int64_t parsed_x, parsed_y;
    char b[32], c[32];
    enum type type;
    bool solved;
};
int user_compare(const void *a, const void *b, void *udata) { return strcmp((const char *)a, (const char *)b); }
uint64_t user_hash(const void *item, uint64_t seed0, uint64_t seed1) {
    char const *name = item;
    return hashmap_sip(name, strlen(name), seed0, seed1);
}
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
    printf("len = %d\n", len);
    char *end = mapped + len;
    char *ptr = mapped;
    struct hashmap *map = hashmap_new(sizeof(struct entry), 0, 0, 0, user_hash, user_compare, NULL, NULL);
    while (ptr < end - 2) {
        char a[32], b[32], c[32];
        int64_t x, y;

        if (*ptr == '\n') {
            ptr += 1;
            struct entry entry = {0};
            if (sscanf(ptr, "%s is at %ld,%ld", entry.a, &entry.x, &entry.y) == 3) {
                printf("case1\n");
                entry.type = ORIGIN;
                entry.solved = true;

            } else if (sscanf(ptr, "%s is between %s  and %s", entry.a, entry.b, entry.c) == 3) {
                printf("case2\n");
                entry.type = BETWEEN;
            } else if (sscanf(ptr, "%s is %ld,%ld from %s", entry.a, &entry.parsed_x, &entry.parsed_y, entry.b) == 4) {
                printf("case3\n");
                entry.type = OFFSET;
            } else {
                printf("couldnt parse\n");
                continue;
            }
            hashmap_set(map, &entry);
        }
        ptr += 1;
    }
    printf("hash size = %d", hashmap_count(map));
    printf("solving....\n");

    struct entry *target = (struct entry *)hashmap_get(map, "PG");
    printf("Target dep = %s, %s, %ld, %ld \n", target->b, target->c, target->x, target->y);
    uint64_t couldnt = 0;
    size_t iter = 0;
    void *item;
    // while (hashmap_iter(map, &iter, &item)) {
    // const struct entry *entry = item;
    // printf("%s\n", entry->a);
    // struct entry *target = entry;
    // printf("Target dep = %s, %s, %ld, %ld \n", target->b, target->c, target->x, target->y);
    struct entry *tmp = (struct entry *)hashmap_get(map, target->a);
    while (!target->solved) {
        printf("getting %s\n", tmp->a);
        tmp = (struct entry *)hashmap_get(map, tmp->a);
        if (tmp->solved) {
            tmp = tmp->prev;
        }
        switch (tmp->type) {
        case BETWEEN: {
            struct entry *dep1 = (struct entry *)hashmap_get(map, tmp->b);
            struct entry *dep2 = (struct entry *)hashmap_get(map, tmp->c);
            if (dep1 == NULL || dep2 == NULL) {
                printf("cant solve\n");
                couldnt += 1;
                target->solved = true;
                continue;
            }
            if (!dep1->solved) {
                dep1->prev = tmp;
                tmp = dep1;
                continue;
            } else if (!dep2->solved) {
                dep2->prev = tmp;
                tmp = dep2;
                continue;
            } else {
                tmp->solved = true;
                tmp->x = (dep1->x + dep2->x) / 2;
                tmp->y = (dep1->y + dep2->y) / 2;
                // printf("B%s = %ld, %ld\n", tmp->a, tmp->x, tmp->y);
                tmp = tmp->prev;
                // Here we actually solve for between
                break;
            }
        }
        case OFFSET: {
            void *t = hashmap_get(map, tmp->b);
            if (t == NULL) {
                couldnt += 1;
                target->solved = true;
                // printf("couldnt look up %s\n", tmp->b);
                break;
            }

            struct entry *dep1 = (struct entry *)t;
            if (!dep1->solved) {
                dep1->prev = tmp;
                tmp = dep1;
                continue;
            } else {
                // Here we actually solve for offset
                tmp->x = dep1->x + tmp->parsed_x;
                tmp->y = dep1->y + tmp->parsed_y;
                tmp->solved = true;
                // printf("O%s = %ld, %ld\n", tmp->a, tmp->x, tmp->y);
                tmp = tmp->prev;
                break;
            }
        }
        case ORIGIN:
            tmp->solved = true;
            // printf("S%s = %ld, %ld\n", tmp->a, tmp->x, tmp->y);
            tmp = tmp->prev; // here we just jump back
            break;
        }
    }
    // }
    printf("solved %d\n", iter);
    printf("%d was fake\n", couldnt);
    struct entry *PG = (struct entry *)hashmap_get(map, "PG");
    printf("%s %ld, %ld", PG->a, PG->x, PG->y);

    printf("hash size = %d", hashmap_count(map));
    hashmap_free(map);
    if (mapped != NULL) {
        munmap(mapped, len);
    }
}
