#ifndef SORT_H
#define SORT_H

#include <stddef.h>
#include <stdio.h>

unsigned long long bubble_sort(int data[], size_t n);
unsigned long long bubble_sort_comparison_count(size_t n);
unsigned long long merge_sort(int data[], size_t n, FILE *recursive_file);
unsigned long long quick_sort(int data[], size_t n, FILE *recursive_file);

#endif
