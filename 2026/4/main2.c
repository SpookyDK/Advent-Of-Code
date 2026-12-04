#include <fcntl.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

static char input[] = "input2.txt";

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

    uint32_t max_letters = 0;
    uint32_t instructions = 0;
    uint32_t lines = 0;
    char letter = 0;
    uint64_t offset = 0;
    while (offset < len) {
        char *buffer = mapped + offset;
        uint64_t remaining = len - offset;
        // printf("%s", buffer);
        lines += 1;
        char *know_letters = calloc(remaining, 1);
        uint64_t *know_letters_idx = calloc(remaining, sizeof(uint64_t));
        uint64_t index = 0;
        uint32_t unknown = 0;
        uint32_t known = 0;
        while (index < remaining && buffer[index] != '\n') {

            if (buffer[index] == '?') {
                unknown += 1;
            } else {

                if (buffer[index] != letter) {
                    letter = buffer[index];
                }
                know_letters[known] = buffer[index];
                know_letters_idx[known] = index;
                known += 1;
            }
            index += 1;
        }
        uint32_t length = index;
        offset += (index < remaining) ? (index + 1) : index;
        // Solves all the simple ones
        if (known == 1 || known == 0) {
            instructions += 1;
            // printf("cheap +1 for %s", buffer);
            free(know_letters);
            free(know_letters_idx);
            continue;
        }
        if (known > max_letters) {
            max_letters = known;
        }
        // Now i should only consider using the letter i know,
        // Lets start by finding the continous nature
        // o??v???y
        // I need to find a string that is atleast the length of the amount of letters, than can hit all letters
        // printf("ready to solving for %d %s", known, buffer);
        for (int i = 1590; i < len; i++) { // string size
            char *string = calloc(i, 1);
            for (int t = 0; t < i; t++) {
                string[t] = know_letters[0]; // ensures all letters a filled
            }
            // what if i loop through my letters, and then insert them
            int j = 0;
            for (j; j < known; j++) {
                uint64_t idx = know_letters_idx[j] % i;
                string[idx] = know_letters[j]; // think this generates it?
            }
            // now i do string cmp
            bool passed = true;
            // printf("#####\n");
            for (int b = 0; b < length; b++) {
                // printf("cmp %c %c\n", buffer[b], string[b % i]);
                if (buffer[b] != string[b % i] && buffer[b] != '?') {
                    passed = false;
                    // printf("failed\n");
                    break;
                }
            }
            if (passed) {
                // printf("passed %d %s\n", i, string);
                // printf("buf = %s\n", buffer);
                // printf("string = %s\n", string);
                instructions += i;
                free(string);
                break;
            }
            free(string);
        }
        free(know_letters);
        free(know_letters_idx);
    }
    if (mapped != NULL) {
        munmap(mapped, len);
    }

    //
    // printf("read %d lines\n", lines);
    // printf("max %d letter\n", max_letters);
    // printf("instructoins %d \n", instructions);
}
