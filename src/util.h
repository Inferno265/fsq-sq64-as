#ifndef UTIL_H
#define UTIL_H
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

char **split_string(const char *str, char del, size_t *out_count);

#endif // UITL_H