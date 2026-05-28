#ifdef __MINGW32__
#define __USE_MINGW_ANSI_STDIO 1
#endif

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "knapsack.h"
#include "sort.h"
#include "utils.h"

#define BUBBLE_RUN_LIMIT 10000
#define KNAPSACK_ITEM_COUNT 1000
#define KNAPSACK_MAX_ITEM_COUNT 320000
#define KNAPSACK_DP_MAX_ITEM_COUNT 10000
#define KNAPSACK_MAX_WEIGHT 100
#define KNAPSACK_MAX_VALUE 1000

static double elapsed_ms(clock_t start, clock_t end)
{
    return (double)(end - start) * 1000.0 / (double)CLOCKS_PER_SEC;
}

int main(void)
{
    const size_t sizes[] = {10, 100, 1000, 2000, 5000, 10000, 100000};
    const size_t size_count = sizeof(sizes) / sizeof(sizes[0]);

    if (ensure_directory("result") != 0) {
        fprintf(stderr, "Failed to create result directory.\n");
        return 1;
    }

    FILE *sort_result = fopen("result/sort_result.csv", "w");
    if (sort_result == NULL) {
        fprintf(stderr, "Failed to open result/sort_result.csv.\n");
        return 1;
    }

    FILE *recursive_size = fopen("result/recursive_size.csv", "w");
    if (recursive_size == NULL) {
        fprintf(stderr, "Failed to open result/recursive_size.csv.\n");
        fclose(sort_result);
        return 1;
    }

    fprintf(sort_result, "n,bubble_count,merge_count,quick_count\n");
    fprintf(recursive_size, "algorithm,n,sub_problem_size\n");

    for (size_t i = 0; i < size_count; ++i) {
        const size_t n = sizes[i];
        unsigned long long bubble_count;
        unsigned long long merge_count;
        unsigned long long quick_count;

        int *base = generate_random_array(n, (unsigned int)(2026U + n));
        int *bubble_data = NULL;
        int *merge_data = NULL;
        int *quick_data = NULL;

        if (base == NULL) {
            fprintf(stderr, "Memory allocation failed for n=%zu.\n", n);
            fclose(sort_result);
            fclose(recursive_size);
            return 1;
        }

        bubble_data = copy_array(base, n);
        merge_data = copy_array(base, n);
        quick_data = copy_array(base, n);

        if (bubble_data == NULL || merge_data == NULL || quick_data == NULL) {
            fprintf(stderr, "Memory allocation failed for n=%zu.\n", n);
            free(base);
            free(bubble_data);
            free(merge_data);
            free(quick_data);
            fclose(sort_result);
            fclose(recursive_size);
            return 1;
        }

        if (n <= BUBBLE_RUN_LIMIT) {
            bubble_count = bubble_sort(bubble_data, n);
            if (!is_sorted(bubble_data, n)) {
                fprintf(stderr, "Bubble sort failed for n=%zu.\n", n);
                free(base);
                free(bubble_data);
                free(merge_data);
                free(quick_data);
                fclose(sort_result);
                fclose(recursive_size);
                return 1;
            }
        } else {
            bubble_count = bubble_sort_comparison_count(n);
        }

        merge_count = merge_sort(merge_data, n, recursive_size);
        quick_count = quick_sort(quick_data, n, recursive_size);

        if (!is_sorted(merge_data, n) || !is_sorted(quick_data, n)) {
            fprintf(stderr, "Sort verification failed for n=%zu.\n", n);
            free(base);
            free(bubble_data);
            free(merge_data);
            free(quick_data);
            fclose(sort_result);
            fclose(recursive_size);
            return 1;
        }

        fprintf(sort_result, "%zu,%llu,%llu,%llu\n", n, bubble_count, merge_count, quick_count);
        printf("Finished n=%zu\n", n);

        free(base);
        free(bubble_data);
        free(merge_data);
        free(quick_data);
    }

    fclose(sort_result);
    fclose(recursive_size);

    printf("Results written to result/sort_result.csv and result/recursive_size.csv\n");

    if (ensure_directory("data") != 0) {
        fprintf(stderr, "Failed to create data directory.\n");
        return 1;
    }

    Item *items = generate_random_items(
        KNAPSACK_MAX_ITEM_COUNT,
        20260528U,
        KNAPSACK_MAX_WEIGHT,
        KNAPSACK_MAX_VALUE
    );

    if (items == NULL) {
        fprintf(stderr, "Failed to generate knapsack items.\n");
        return 1;
    }

    if (write_items_to_csv("data/items_1000.csv", items, KNAPSACK_ITEM_COUNT) != 0) {
        fprintf(stderr, "Failed to write data/items_1000.csv.\n");
        free(items);
        return 1;
    }

    printf("Knapsack item data written to data/items_1000.csv\n");

    FILE *knapsack_result = fopen("result/knapsack_result.csv", "w");
    if (knapsack_result == NULL) {
        fprintf(stderr, "Failed to open result/knapsack_result.csv.\n");
        free(items);
        return 1;
    }

    FILE *knapsack_selected_items = fopen("result/knapsack_selected_items.csv", "w");
    if (knapsack_selected_items == NULL) {
        fprintf(stderr, "Failed to open result/knapsack_selected_items.csv.\n");
        fclose(knapsack_result);
        free(items);
        return 1;
    }

    const size_t item_counts[] = {
        1000, 2000, 3000, 4000, 5000,
        6000, 7000, 8000, 9000, 10000,
        20000, 40000, 80000, 160000, 320000
    };
    const int capacities[] = {10000, 100000, 1000000};
    const size_t item_count_size = sizeof(item_counts) / sizeof(item_counts[0]);
    const size_t capacity_size = sizeof(capacities) / sizeof(capacities[0]);

    fprintf(knapsack_result, "algorithm,n,capacity,total_value,total_weight,time_ms,status\n");
    fprintf(knapsack_selected_items, "algorithm,n,capacity,item_id,weight,value\n");

    for (size_t i = 0; i < item_count_size; ++i) {
        size_t n = item_counts[i];

        for (size_t j = 0; j < capacity_size; ++j) {
            int capacity = capacities[j];
            clock_t start;
            clock_t end;
            KnapsackResult greedy_result;
            KnapsackResult dp_result;
            double greedy_time_ms;
            double dp_time_ms;

            start = clock();
            greedy_result = greedy_knapsack(items, n, capacity);
            end = clock();
            greedy_time_ms = elapsed_ms(start, end);

            if (greedy_result.total_value < 0) {
                fprintf(stderr, "Greedy knapsack failed for n=%zu, capacity=%d.\n", n, capacity);
                fclose(knapsack_result);
                fclose(knapsack_selected_items);
                free(items);
                return 1;
            }

            fprintf(
                knapsack_result,
                "greedy,%zu,%d,%lld,%d,%.3f,OK\n",
                n,
                capacity,
                greedy_result.total_value,
                greedy_result.total_weight,
                greedy_time_ms
            );

            if (write_greedy_selected_items(knapsack_selected_items, items, n, capacity) != 0) {
                fprintf(stderr, "Failed to write greedy selected items for n=%zu, capacity=%d.\n", n, capacity);
                fclose(knapsack_result);
                fclose(knapsack_selected_items);
                free(items);
                return 1;
            }

            /*
             * One-dimensional DP has O(nC) time complexity. When n and C are
             * both large, runtime becomes too long, so DP is tested only within
             * the acceptable item-count range and larger cases are marked as
             * SKIPPED in the CSV.
             */
            if (n > KNAPSACK_DP_MAX_ITEM_COUNT) {
                fprintf(
                    knapsack_result,
                    "dp,%zu,%d,SKIPPED,SKIPPED,SKIPPED,SKIPPED\n",
                    n,
                    capacity
                );
                printf("Knapsack DP skipped n=%zu, capacity=%d\n", n, capacity);
                continue;
            }

            start = clock();
            dp_result = dp_knapsack(items, n, capacity);
            end = clock();
            dp_time_ms = elapsed_ms(start, end);

            if (dp_result.total_value < 0) {
                fprintf(stderr, "DP knapsack failed for n=%zu, capacity=%d.\n", n, capacity);
                fclose(knapsack_result);
                fclose(knapsack_selected_items);
                free(items);
                return 1;
            }

            /*
             * Current one-dimensional DP version is mainly used for performance
             * testing and does not recover the concrete selected item set.
             */
            fprintf(
                knapsack_result,
                "dp,%zu,%d,%lld,%d,%.3f,OK\n",
                n,
                capacity,
                dp_result.total_value,
                dp_result.total_weight,
                dp_time_ms
            );

            printf("Knapsack finished n=%zu, capacity=%d\n", n, capacity);
        }
    }

    fclose(knapsack_result);
    printf("Knapsack results written to result/knapsack_result.csv\n");

    FILE *knapsack_small_result = fopen("result/knapsack_small_result.csv", "w");
    if (knapsack_small_result == NULL) {
        fprintf(stderr, "Failed to open result/knapsack_small_result.csv.\n");
        fclose(knapsack_selected_items);
        free(items);
        return 1;
    }

    const size_t small_item_counts[] = {20, 22, 24};
    const int small_capacities[] = {100, 200, 500};
    const size_t small_item_count_size = sizeof(small_item_counts) / sizeof(small_item_counts[0]);
    const size_t small_capacity_size = sizeof(small_capacities) / sizeof(small_capacities[0]);

    fprintf(knapsack_small_result, "algorithm,n,capacity,total_value,total_weight,time_ms\n");

    for (size_t i = 0; i < small_item_count_size; ++i) {
        size_t n = small_item_counts[i];

        for (size_t j = 0; j < small_capacity_size; ++j) {
            int capacity = small_capacities[j];
            clock_t start;
            clock_t end;
            KnapsackResult brute_force_result;
            KnapsackResult backtracking_result;
            double brute_force_time_ms;
            double backtracking_time_ms;

            start = clock();
            brute_force_result = brute_force_knapsack(items, n, capacity);
            end = clock();
            brute_force_time_ms = elapsed_ms(start, end);

            if (brute_force_result.total_value < 0) {
                fprintf(stderr, "Brute force knapsack failed for n=%zu, capacity=%d.\n", n, capacity);
                fclose(knapsack_small_result);
                fclose(knapsack_selected_items);
                free(items);
                return 1;
            }

            fprintf(
                knapsack_small_result,
                "brute_force,%zu,%d,%lld,%d,%.3f\n",
                n,
                capacity,
                brute_force_result.total_value,
                brute_force_result.total_weight,
                brute_force_time_ms
            );

            if (write_brute_force_selected_items(knapsack_selected_items, items, n, capacity) != 0) {
                fprintf(stderr, "Failed to write brute force selected items for n=%zu, capacity=%d.\n", n, capacity);
                fclose(knapsack_small_result);
                fclose(knapsack_selected_items);
                free(items);
                return 1;
            }

            start = clock();
            backtracking_result = backtracking_knapsack(items, n, capacity);
            end = clock();
            backtracking_time_ms = elapsed_ms(start, end);

            fprintf(
                knapsack_small_result,
                "backtracking,%zu,%d,%lld,%d,%.3f\n",
                n,
                capacity,
                backtracking_result.total_value,
                backtracking_result.total_weight,
                backtracking_time_ms
            );

            if (write_backtracking_selected_items(knapsack_selected_items, items, n, capacity) != 0) {
                fprintf(stderr, "Failed to write backtracking selected items for n=%zu, capacity=%d.\n", n, capacity);
                fclose(knapsack_small_result);
                fclose(knapsack_selected_items);
                free(items);
                return 1;
            }

            printf("Small knapsack finished n=%zu, capacity=%d\n", n, capacity);
        }
    }

    fclose(knapsack_small_result);
    fclose(knapsack_selected_items);
    free(items);
    printf("Small knapsack results written to result/knapsack_small_result.csv\n");
    printf("Knapsack selected items written to result/knapsack_selected_items.csv\n");

    return 0;
}
