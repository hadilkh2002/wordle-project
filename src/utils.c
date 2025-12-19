#include "utils.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Remove trailing newline character from a string (if present)
void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

// Convert all characters in a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = (char)tolower((unsigned char)str[i]);
    }
}

// Check if a string contains only alphabetic characters
bool is_alpha_string(const char *str) {
    for (int i = 0; str[i]; i++) {
        if (!isalpha((unsigned char)str[i])) {
            return false;
        }
    }
    return true;
}

// Read a line of input safely into a buffer
bool read_line(char *buffer, size_t size) {
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return false;
    }
    trim_newline(buffer);
    return true;
}
