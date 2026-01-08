#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <table.h>
#include <util.h>

typedef int bool;
#define true 1
#define false 0

#define LOG_INFO 0
#define LOG_WARNING 1
#define LOG_ERROR 2
#define LOG_FATAL 3

#define RED "\033[31m"
#define RESET "\033[0m"


// --- Logging functions ---

const char *rhs_after_last_backslash(const char *s) {
    const char *p = strrchr(s, '\\');
    return p ? p + 1 : s;
}

void user_log(int severity, const char* msg, const char* prog) {
    switch (severity) {
        case LOG_FATAL:
            printf("%s: %sfatal error:%s %s\n", prog, RED, RESET, msg);
            printf("compilation terminated.\n");
            break;
        case LOG_ERROR:
            printf("%s: error: %s\n", prog, msg);
            break;
        case LOG_WARNING:
            printf("%s: warning: %s\n", prog, msg);
            break;
        case LOG_INFO:
            printf("%s: info: %s\n", prog, msg);
            break;
    }
}

// --- Dynamic array push_back ---

void push_back(char** arr, size_t* index, char value) {
    char* temp = realloc(*arr, (*index + 1) * sizeof(char));
    if (!temp) {
        user_log(LOG_FATAL, "couldn't allocate array properly", "fsq-sq64-as.exe");
        return;
    }
    *arr = temp;
    (*arr)[*index] = value;
    (*index)++; // increment index in caller
}

// --- Main program ---

int main(int argc, char** argv) {
    if (argc < 2) {
        user_log(LOG_FATAL, "no input files", rhs_after_last_backslash(argv[0]));
        return 1;
    }

    bool debugSymbols = false;
    FILE *input_file = NULL;
    FILE *output_file = NULL;

    // --- Parse arguments ---
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-g") == 0) {
            debugSymbols = true;
        } else if (strcmp(argv[i], "-f") == 0) {
            if (i + 1 >= argc) {
                user_log(LOG_FATAL, "argument to '-f' is missing", rhs_after_last_backslash(argv[0]));
                return 1;
            }
            input_file = fopen(argv[i + 1], "r");
            if (!input_file) {
                char buf[256];
                snprintf(buf, sizeof(buf), "cannot open file '%s'", argv[i + 1]);
                user_log(LOG_FATAL, buf, rhs_after_last_backslash(argv[0]));
                return 1;
            }
            i++; // skip filename argument
        } else if (strcmp(argv[i], "-o") == 0) {
            if (i + 1 >= argc) {
                user_log(LOG_FATAL, "argument to '-o' is missing", rhs_after_last_backslash(argv[0]));
                return 1;
            }
            output_file = fopen(argv[i + 1], "wb");
            if (!output_file) {
                char buf[256];
                snprintf(buf, sizeof(buf), "cannot open file '%s'", argv[i + 1]);
                user_log(LOG_FATAL, buf, rhs_after_last_backslash(argv[0]));
                return 1;
            }
            i++; // skip filename argument
        } else {
            char buf[256];
            snprintf(buf, sizeof(buf), "unrecognized argument '%s'", argv[i]);
            user_log(LOG_FATAL, buf, rhs_after_last_backslash(argv[0]));
            return 1;
        }
    }

    // --- Prepare dynamic array with magic numbers ---
    size_t index = 0;
    char *data = NULL;

    push_back(&data, &index, 0x46); // F
    push_back(&data, &index, 0x53); // S
    push_back(&data, &index, 0x51); // Q

    // --- Check input file ---
    if (!input_file) {
        user_log(LOG_FATAL, "no input files specified", rhs_after_last_backslash(argv[0]));
        free(data);
        return 1;
    }

    // --- Check output file ---
    if (!output_file) {
        output_file = fopen("a.out", "wb");
        if (!output_file) {
            user_log(LOG_FATAL, "cannot open file 'a.out'", rhs_after_last_backslash(argv[0]));
            free(data);
            return 1;
        }
    }
    char buffer[256];
    while (fgets(buffer, 256, input_file)) {
        size_t count;
        char** split_lines = split_string(&buffer, ' ', &count);
        for (size_t i = 0; i < count; ++i) {
            if (strcmp(split_lines[i], ".globl") == 0 || strcmp(split_lines[i], ".global")) {
                push_back(&data, &index, GLOBL);
            } else if ()
        }
    }

    // --- Write the dynamic array ---
    fwrite(data, 1, index, output_file); // write all bytes
    free(data);

    fclose(input_file);
    fclose(output_file);

    if (debugSymbols) {
        user_log(LOG_INFO, "debug symbols enabled", rhs_after_last_backslash(argv[0]));
    }

    return 0;
}
