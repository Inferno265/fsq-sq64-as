#include <util.h>

char **split_string(const char *str, char del, size_t *out_count) {
    if (!str) return NULL;

    // First pass: count how many substrings we will have
    size_t count = 1; // at least one substring
    for (const char *p = str; *p; ++p) {
        if (*p == del) count++;
    }

    // Allocate array of char* (for substrings)
    char **result = malloc(sizeof(char*) * count);
    if (!result) return NULL;

    size_t idx = 0;
    const char *start = str;
    for (const char *p = str; ; ++p) {
        if (*p == del || *p == '\0') {
            size_t len = p - start;
            result[idx] = malloc(len + 1); // +1 for null terminator
            if (!result[idx]) {
                // On allocation failure, free everything allocated so far
                for (size_t j = 0; j < idx; ++j) free(result[j]);
                free(result);
                return NULL;
            }
            strncpy(result[idx], start, len);
            result[idx][len] = '\0';
            idx++;
            start = p + 1;
        }
        if (*p == '\0') break;
    }

    if (out_count) *out_count = count;
    return result;
}