#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "wordle.h"
#include "utils.h"

#define MAX_ATTEMPTS 6
#define DICT_PATH "dict/words.txt"

int main(void) {
    char **dictionary = NULL;
    int dict_size = 0;

    // Load dictionary
    dictionary = load_dictionary(DICT_PATH, &dict_size);
    if (!dictionary || dict_size == 0) {
        fprintf(stderr, "Failed to load dictionary.\n");
        return 1;
    }

    // Pick target word
    char target[WORD_LEN + 1];
    pick_random_target(target,(const char *const *) dictionary, dict_size);

    // Game loop
    char guess[WORD_LEN + 2]; // +1 for newline, +1 for null terminator
    feedback feedback[WORD_LEN];
    int attempts = 0;

    printf("Welcome to Wordle!\nGuess the %d-letter word.\n", WORD_LEN);

    while (attempts < MAX_ATTEMPTS) {
        printf("\nAttempt %d/%d: ", attempts + 1, MAX_ATTEMPTS);

        if (!read_line(guess, sizeof(guess))) {
            printf("Input error. Try again.\n");
            continue;
        }

        to_lowercase(guess);

        if ((int)strlen(guess) != WORD_LEN || !is_alpha_string(guess)) {
            printf("Please enter a %d-letter alphabetic word.\n", WORD_LEN);
            continue;
        }

        if (!is_valid_word(guess,(const char *const *) dictionary, dict_size)) {
            printf("Not in dictionary.\n");
            continue;
        }

        compute_feedback(guess, target, feedback);
        print_feedback(guess, feedback);
        attempts++;

        if (strcmp(guess, target) == 0) {
            printf("You guessed it in %d tries!\n", attempts);
            break;
        }
    }

    if (strcmp(guess, target) != 0) {
        printf("Out of attempts. The word was: %s\n", target);
    }

    free_dictionary(dictionary, dict_size);
    return 0;
}
