#ifndef WORDLE_H
#define WORDLE_H

#include <stdbool.h>

#define WORD_LEN 5

#define Grey 0
#define Yellow 1
#define Green 2

typedef struct{
    char letter;
    int state;
} feedback;

char **load_dictionary(const char *path, int *out_size);
void free_dictionary(char **dict, int dict_size);

bool is_valid_word(const char *word, const char *const *dict, int dict_size);
void pick_random_target(char *out_target, const char *const *dict, int dict_size);

void compute_feedback(const char *guess, const char *target, feedback *fb);
void print_feedback(const char *guess, const feedback *fb);

#endif