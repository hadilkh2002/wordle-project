#define _POSIX_C_SOURCE 200809L
#include "wordle.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>


char **load_dictionary(const char *path, int *out_size) {
    FILE *fp = fopen(path, "r");
    if (!fp) {
        fprintf(stderr, "Error: could not open dictionary file %s\n", path);
        *out_size = 0;
        return NULL;
    }

    int capacity = 2300;
    int size = 0;
    char **dict = malloc(capacity * sizeof(char *));
    char buffer[WORD_LEN + 10]; // allow newline

    while (fgets(buffer, sizeof(buffer), fp)) {
        buffer[strcspn(buffer, "\n")] = '\0'; // strip newline
        if ((int)strlen(buffer) == WORD_LEN) {
            if (size >= capacity) {
                capacity *= 2;
                dict = realloc(dict, capacity * sizeof(char *));
            }
            dict[size] = strdup(buffer);
            size++;
        }
    }

    fclose(fp);
    *out_size = size;
    return dict;
}

void free_dictionary(char **dict, int dict_size) {
    for (int i = 0; i < dict_size; i++) {
        free(dict[i]);   // free each word we strdup’d
    }
    free(dict);          // free the array of pointers itself
}


bool is_valid_word(const char *word, const char *const *dict, int dict_size) {
    for (int i = 0; i < dict_size; i++) {
        if (strcmp(word, dict[i]) == 0) {
            return true;   // found a match
        }
    }
    return false;          // no match found
}

void pick_random_target(char *out_target, const char *const *dict, int dict_size) {
    // Seed the random number generator (only once per program ideally)
    static bool seeded = false;
    if (!seeded) {
        srand((unsigned int)time(NULL));
        seeded = true;
    }

    // Pick a random index
    int index = rand() % dict_size;

    // Copy the chosen word into out_target
    strcpy(out_target, dict[index]);
}


void compute_feedback(const char *guess, const char *target, feedback *fb) {
    // Step 1: mark everything GRAY by default
    for (int i = 0; i < WORD_LEN; i++) {
        fb[i].letter = guess[i];
        fb[i].state = Grey;
    }

    // Step 2: mark GREEN (correct letter, correct position)
    for (int i = 0; i < WORD_LEN; i++) {
        if (guess[i] == target[i]) {
            fb[i].state = Green;
        }
    }

    // Step 3: mark YELLOW (correct letter, wrong position)
    for (int i = 0; i < WORD_LEN; i++) {
        if (fb[i].state == Grey) { // only check letters not already GREEN
            for (int j = 0; j < WORD_LEN; j++) {
                if (guess[i] == target[j] && fb[i].state != Green) {
                    fb[i].state = Yellow;
                    break;
                }
            }
        }
    }
}


void print_feedback(const char *guess, const feedback *fb) {
    for (int i = 0; i < WORD_LEN; i++) {
        char c = guess[i];
        switch (fb[i].state) {
            case Green:
                printf("[ %c ] ", c);   // correct letter, correct spot
                break;
            case Yellow:
                printf("( %c ) ", c);   // correct letter, wrong spot
                break;
            case Grey:
            default:
                printf("  %c   ", c);   // letter not in word
                break;
        }
    }
    printf("\n");
}
