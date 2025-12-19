#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>
#include <stddef.h>

// Remove trailing newline from a string
void trim_newline(char *str);

// Convert a string to lowercase
void to_lowercase(char *str);

// Check if a string contains only alphabetic characters
bool is_alpha_string(const char *str);

// Read a line of input safely
bool read_line(char *buffer, size_t size);

#endif 