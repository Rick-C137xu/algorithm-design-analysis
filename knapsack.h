#ifndef KNAPSACK_H
#define KNAPSACK_H

#ifdef __MINGW32__
#define __USE_MINGW_ANSI_STDIO 1
#endif

#include <stddef.h>
#include <stdio.h>

typedef struct {
    int id;
    int weight;
    int value;
} Item;

typedef struct {
    long long total_value;
    int total_weight;
} KnapsackResult;

Item *generate_random_items(size_t count, unsigned int seed, int max_weight, int max_value);
int write_items_to_csv(const char *path, const Item items[], size_t count);
KnapsackResult greedy_knapsack(const Item items[], size_t count, int capacity);
KnapsackResult dp_knapsack(const Item items[], size_t count, int capacity);
KnapsackResult brute_force_knapsack(const Item items[], size_t count, int capacity);
KnapsackResult backtracking_knapsack(const Item items[], size_t count, int capacity);
int write_greedy_selected_items(FILE *file, const Item items[], size_t count, int capacity);
int write_brute_force_selected_items(FILE *file, const Item items[], size_t count, int capacity);
int write_backtracking_selected_items(FILE *file, const Item items[], size_t count, int capacity);

#endif
