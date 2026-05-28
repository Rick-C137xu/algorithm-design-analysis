#include "knapsack.h"

#include <stdio.h>
#include <stdlib.h>

static int compare_items_by_ratio(const void *left, const void *right)
{
    const Item *a = (const Item *)left;
    const Item *b = (const Item *)right;
    long long left_score = (long long)a->value * b->weight;
    long long right_score = (long long)b->value * a->weight;

    if (left_score > right_score) {
        return -1;
    }

    if (left_score < right_score) {
        return 1;
    }

    if (a->value != b->value) {
        return b->value - a->value;
    }

    return a->weight - b->weight;
}

Item *generate_random_items(size_t count, unsigned int seed, int max_weight, int max_value)
{
    Item *items;

    if (count == 0 || max_weight <= 0 || max_value <= 0) {
        return NULL;
    }

    items = (Item *)malloc(count * sizeof(Item));
    if (items == NULL) {
        return NULL;
    }

    srand(seed);
    for (size_t i = 0; i < count; ++i) {
        items[i].id = (int)(i + 1);
        items[i].weight = rand() % max_weight + 1;
        items[i].value = rand() % max_value + 1;
    }

    return items;
}

int write_items_to_csv(const char *path, const Item items[], size_t count)
{
    FILE *file;

    if (path == NULL || items == NULL) {
        return -1;
    }

    file = fopen(path, "w");
    if (file == NULL) {
        return -1;
    }

    fprintf(file, "id,weight,value\n");
    for (size_t i = 0; i < count; ++i) {
        fprintf(file, "%d,%d,%d\n", items[i].id, items[i].weight, items[i].value);
    }

    fclose(file);
    return 0;
}

KnapsackResult greedy_knapsack(const Item items[], size_t count, int capacity)
{
    KnapsackResult result = {0, 0};
    Item *sorted_items;

    if (items == NULL || count == 0 || capacity <= 0) {
        return result;
    }

    sorted_items = (Item *)malloc(count * sizeof(Item));
    if (sorted_items == NULL) {
        result.total_value = -1;
        result.total_weight = -1;
        return result;
    }

    for (size_t i = 0; i < count; ++i) {
        sorted_items[i] = items[i];
    }

    qsort(sorted_items, count, sizeof(Item), compare_items_by_ratio);

    for (size_t i = 0; i < count; ++i) {
        if (result.total_weight + sorted_items[i].weight <= capacity) {
            result.total_weight += sorted_items[i].weight;
            result.total_value += sorted_items[i].value;
        }
    }

    free(sorted_items);
    return result;
}

int write_greedy_selected_items(FILE *file, const Item items[], size_t count, int capacity)
{
    Item *sorted_items;
    int total_weight = 0;

    if (file == NULL || items == NULL || capacity <= 0) {
        return -1;
    }

    sorted_items = (Item *)malloc(count * sizeof(Item));
    if (sorted_items == NULL) {
        return -1;
    }

    for (size_t i = 0; i < count; ++i) {
        sorted_items[i] = items[i];
    }

    qsort(sorted_items, count, sizeof(Item), compare_items_by_ratio);

    for (size_t i = 0; i < count; ++i) {
        if (total_weight + sorted_items[i].weight <= capacity) {
            total_weight += sorted_items[i].weight;
            fprintf(
                file,
                "greedy,%zu,%d,%d,%d,%d\n",
                count,
                capacity,
                sorted_items[i].id,
                sorted_items[i].weight,
                sorted_items[i].value
            );
        }
    }

    free(sorted_items);
    return 0;
}

KnapsackResult dp_knapsack(const Item items[], size_t count, int capacity)
{
    KnapsackResult result = {0, 0};
    long long *dp;
    int *dp_weight;
    int active_capacity = 0;

    if (items == NULL || count == 0 || capacity <= 0) {
        return result;
    }

    dp = (long long *)calloc((size_t)capacity + 1U, sizeof(long long));
    dp_weight = (int *)calloc((size_t)capacity + 1U, sizeof(int));

    if (dp == NULL || dp_weight == NULL) {
        free(dp);
        free(dp_weight);
        result.total_value = -1;
        result.total_weight = -1;
        return result;
    }

    for (size_t i = 0; i < count; ++i) {
        int weight = items[i].weight;
        int value = items[i].value;

        if (weight <= 0 || weight > capacity) {
            continue;
        }

        active_capacity += weight;
        if (active_capacity > capacity) {
            active_capacity = capacity;
        }

        for (int c = active_capacity; c >= weight; --c) {
            long long candidate_value = dp[c - weight] + value;
            int candidate_weight = dp_weight[c - weight] + weight;

            if (
                candidate_value > dp[c] ||
                (candidate_value == dp[c] && candidate_weight < dp_weight[c])
            ) {
                dp[c] = candidate_value;
                dp_weight[c] = candidate_weight;
            }
        }
    }

    result.total_value = dp[active_capacity];
    result.total_weight = dp_weight[active_capacity];
    /* TODO: Add selected item id recovery with one-dimensional DP trace data if needed. */

    free(dp);
    free(dp_weight);
    return result;
}

KnapsackResult brute_force_knapsack(const Item items[], size_t count, int capacity)
{
    KnapsackResult result = {0, 0};
    unsigned long long state_count;

    if (items == NULL || count == 0 || capacity <= 0) {
        return result;
    }

    if (count > 24) {
        result.total_value = -1;
        result.total_weight = -1;
        return result;
    }

    state_count = 1ULL << count;
    for (unsigned long long state = 0; state < state_count; ++state) {
        long long value_sum = 0;
        int weight_sum = 0;

        for (size_t i = 0; i < count; ++i) {
            if ((state & (1ULL << i)) != 0ULL) {
                weight_sum += items[i].weight;
                if (weight_sum > capacity) {
                    break;
                }
                value_sum += items[i].value;
            }
        }

        if (
            weight_sum <= capacity &&
            (value_sum > result.total_value ||
             (value_sum == result.total_value && weight_sum < result.total_weight))
        ) {
            result.total_value = value_sum;
            result.total_weight = weight_sum;
        }
    }

    return result;
}

static unsigned long long brute_force_best_state(const Item items[], size_t count, int capacity)
{
    KnapsackResult best = {0, 0};
    unsigned long long best_state = 0;
    unsigned long long state_count = 1ULL << count;

    for (unsigned long long state = 0; state < state_count; ++state) {
        long long value_sum = 0;
        int weight_sum = 0;

        for (size_t i = 0; i < count; ++i) {
            if ((state & (1ULL << i)) != 0ULL) {
                weight_sum += items[i].weight;
                if (weight_sum > capacity) {
                    break;
                }
                value_sum += items[i].value;
            }
        }

        if (
            weight_sum <= capacity &&
            (value_sum > best.total_value ||
             (value_sum == best.total_value && weight_sum < best.total_weight))
        ) {
            best.total_value = value_sum;
            best.total_weight = weight_sum;
            best_state = state;
        }
    }

    return best_state;
}

int write_brute_force_selected_items(FILE *file, const Item items[], size_t count, int capacity)
{
    unsigned long long best_state;

    if (file == NULL || items == NULL || capacity <= 0 || count > 24) {
        return -1;
    }

    best_state = brute_force_best_state(items, count, capacity);

    for (size_t i = 0; i < count; ++i) {
        if ((best_state & (1ULL << i)) != 0ULL) {
            fprintf(
                file,
                "brute_force,%zu,%d,%d,%d,%d\n",
                count,
                capacity,
                items[i].id,
                items[i].weight,
                items[i].value
            );
        }
    }

    return 0;
}

typedef struct {
    const Item *items;
    size_t count;
    int capacity;
    KnapsackResult best;
} BacktrackingContext;

static void backtracking_search(
    BacktrackingContext *context,
    size_t index,
    int current_weight,
    long long current_value
)
{
    if (current_weight > context->capacity) {
        return;
    }

    if (index == context->count) {
        if (
            current_value > context->best.total_value ||
            (current_value == context->best.total_value &&
             current_weight < context->best.total_weight)
        ) {
            context->best.total_value = current_value;
            context->best.total_weight = current_weight;
        }
        return;
    }

    backtracking_search(
        context,
        index + 1,
        current_weight + context->items[index].weight,
        current_value + context->items[index].value
    );
    backtracking_search(context, index + 1, current_weight, current_value);
}

KnapsackResult backtracking_knapsack(const Item items[], size_t count, int capacity)
{
    BacktrackingContext context;

    context.items = items;
    context.count = count;
    context.capacity = capacity;
    context.best.total_value = 0;
    context.best.total_weight = 0;

    if (items == NULL || count == 0 || capacity <= 0) {
        return context.best;
    }

    backtracking_search(&context, 0, 0, 0);
    return context.best;
}

typedef struct {
    const Item *items;
    size_t count;
    int capacity;
    KnapsackResult best;
    unsigned char *current_selected;
    unsigned char *best_selected;
} BacktrackingSelectionContext;

static void backtracking_selection_search(
    BacktrackingSelectionContext *context,
    size_t index,
    int current_weight,
    long long current_value
)
{
    if (current_weight > context->capacity) {
        return;
    }

    if (index == context->count) {
        if (
            current_value > context->best.total_value ||
            (current_value == context->best.total_value &&
             current_weight < context->best.total_weight)
        ) {
            context->best.total_value = current_value;
            context->best.total_weight = current_weight;
            for (size_t i = 0; i < context->count; ++i) {
                context->best_selected[i] = context->current_selected[i];
            }
        }
        return;
    }

    context->current_selected[index] = 1U;
    backtracking_selection_search(
        context,
        index + 1,
        current_weight + context->items[index].weight,
        current_value + context->items[index].value
    );

    context->current_selected[index] = 0U;
    backtracking_selection_search(context, index + 1, current_weight, current_value);
}

int write_backtracking_selected_items(FILE *file, const Item items[], size_t count, int capacity)
{
    BacktrackingSelectionContext context;

    if (file == NULL || items == NULL || capacity <= 0) {
        return -1;
    }

    context.items = items;
    context.count = count;
    context.capacity = capacity;
    context.best.total_value = 0;
    context.best.total_weight = 0;
    context.current_selected = (unsigned char *)calloc(count, sizeof(unsigned char));
    context.best_selected = (unsigned char *)calloc(count, sizeof(unsigned char));

    if (context.current_selected == NULL || context.best_selected == NULL) {
        free(context.current_selected);
        free(context.best_selected);
        return -1;
    }

    backtracking_selection_search(&context, 0, 0, 0);

    for (size_t i = 0; i < count; ++i) {
        if (context.best_selected[i] != 0U) {
            fprintf(
                file,
                "backtracking,%zu,%d,%d,%d,%d\n",
                count,
                capacity,
                items[i].id,
                items[i].weight,
                items[i].value
            );
        }
    }

    free(context.current_selected);
    free(context.best_selected);
    return 0;
}
