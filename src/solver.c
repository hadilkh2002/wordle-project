#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "wordle.h"
#include "utils.h"

#define MAX_ATTEMPTS 6
#define DICT_PATH "dict/words.txt"

bool matches_feedback(const char *word, const char *guess, feedback *fb) {
    feedback test_fb[WORD_LEN];
    compute_feedback(guess, word, test_fb);
    for (int i = 0; i < WORD_LEN; i++) {
        if (test_fb[i].state != fb[i].state) {
            return false;
        }
    }
    return true;
}

int main(void) {
    int dict_size = 0;
    char **dictionary = load_dictionary(DICT_PATH, &dict_size);
    if (!dictionary || dict_size == 0) {
        fprintf(stderr, "Failed to load dictionary.\n");
        return 1;
    }

    char target[WORD_LEN + 1];
    pick_random_target(target, (const char *const *) dictionary, dict_size);

    printf("Solver is trying to guess the word...\n");

    char **candidates = malloc(dict_size * sizeof(char *));
    int candidate_count = dict_size;
    for (int i = 0; i < dict_size; i++) {
        candidates[i] = dictionary[i];
    }

    char guess[WORD_LEN + 1];
    feedback fb[WORD_LEN];
    int attempts = 0;

    while (attempts < MAX_ATTEMPTS) {
        strcpy(guess, candidates[0]);  // naive strategy: pick first candidate
        compute_feedback(guess, target, fb);
        printf("Attempt %d: %s → ", attempts + 1, guess);
        print_feedback(guess, fb);
        attempts++;

        if (strcmp(guess, target) == 0) {
            printf("Solver guessed the word in %d attempts!\n", attempts);
            break;
        }

        // Filter candidates based on feedback
        int new_count = 0;
        for (int i = 0; i < candidate_count; i++) {
            if (matches_feedback(candidates[i], guess, fb)) {
                candidates[new_count++] = candidates[i];
            }
        }
        candidate_count = new_count;

        if (candidate_count == 0) {
            printf("No valid candidates left. Solver failed.\n");
            break;
        }
    }

    if (strcmp(guess, target) != 0) {
        printf("Solver failed to guess the word. It was: %s\n", target);
    }

    free(candidates);
    free_dictionary(dictionary, dict_size);
    return 0;
}
