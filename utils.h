#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>

int ensure_directory(const char *path);
int *generate_random_array(size_t n, unsigned int seed);
int *copy_array(const int source[], size_t n);
int is_sorted(const int data[], size_t n);

#endif
