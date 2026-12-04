#include "stdbool.h"
#include "stdint.h"
#include "stdio.h"

static char input[] = "willy.txt";

int main() {
    FILE *fptr = fopen(input, "r");
    if (fptr == NULL) {
        printf("Failed to open file %s\n", input);
        return 1;
    }

    uint32_t max_letters = 0;
    uint32_t instructions = 0;
    uint32_t lines = 0;
    char letter = 0;
    char buffer[256];
    while (fgets(buffer, 256, fptr)) {
        // printf("%s", buffer);
        lines += 1;
        char know_letters[10];
        char know_letters_idx[10];
        uint32_t index = 0;
        uint32_t unknown = 0;
        uint32_t known = 0;
        while (buffer[index] != '\n') {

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
        // Solves all the simple ones
        if (known == 1 || known == 0) {
            instructions += 1;
            // printf("cheap +1 for %s", buffer);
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
        for (int i = 1; i < 10; i++) { // string size
            char string[i];
            for (int t = 0; t < i; t++) {
                string[t] = know_letters[0]; // ensures all letters a filled
            }
            // what if i loop through my letters, and then insert them
            int j = 0;
            for (j; j < known; j++) {
                uint32_t idx = know_letters_idx[j] % i;
                string[idx] = know_letters[j]; // think this generates it?
            }
            string[i + 1] = '\n';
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

                break;
            }
        }
    }

    //
    // printf("read %d lines\n", lines);
    // printf("max %d letter\n", max_letters);
    // printf("instructoins %d \n", instructions);
}
