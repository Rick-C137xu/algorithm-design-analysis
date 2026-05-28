#ifdef __MINGW32__
#define __USE_MINGW_ANSI_STDIO 1
#endif

#include "sort.h"

#include <stdlib.h>

static void swap_int(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

unsigned long long bubble_sort(int data[], size_t n)
{
    unsigned long long count = 0;

    if (n < 2) {
        return 0;
    }

    for (size_t i = 0; i < n - 1; ++i) {
        for (size_t j = 0; j < n - 1 - i; ++j) {
            ++count;
            if (data[j] > data[j + 1]) {
                swap_int(&data[j], &data[j + 1]);
            }
        }
    }

    return count;
}

unsigned long long bubble_sort_comparison_count(size_t n)
{
    if (n < 2) {
        return 0;
    }

    return (unsigned long long)n * (unsigned long long)(n - 1) / 2ULL;
}

static void record_sub_problem(FILE *file, const char *algorithm, size_t original_n, size_t size)
{
    if (file != NULL && size > 1) {
        fprintf(file, "%s,%zu,%zu\n", algorithm, original_n, size);
    }
}

static unsigned long long merge_ranges(int data[], int temp[], size_t left, size_t mid, size_t right)
{
    unsigned long long count = 0;
    size_t i = left;
    size_t j = mid + 1;
    size_t k = left;

    while (i <= mid && j <= right) {
        ++count;
        if (data[i] <= data[j]) {
            temp[k++] = data[i++];
        } else {
            temp[k++] = data[j++];
        }
    }

    while (i <= mid) {
        temp[k++] = data[i++];
    }

    while (j <= right) {
        temp[k++] = data[j++];
    }

    for (i = left; i <= right; ++i) {
        data[i] = temp[i];
    }

    return count;
}

static unsigned long long merge_sort_range(
    int data[],
    int temp[],
    size_t left,
    size_t right,
    size_t original_n,
    FILE *recursive_file
)
{
    unsigned long long count = 0;
    size_t mid;

    if (left >= right) {
        return 0;
    }

    record_sub_problem(recursive_file, "merge", original_n, right - left + 1);

    mid = left + (right - left) / 2;
    count += merge_sort_range(data, temp, left, mid, original_n, recursive_file);
    count += merge_sort_range(data, temp, mid + 1, right, original_n, recursive_file);
    count += merge_ranges(data, temp, left, mid, right);

    return count;
}

unsigned long long merge_sort(int data[], size_t n, FILE *recursive_file)
{
    unsigned long long count;
    int *temp;

    if (n < 2) {
        return 0;
    }

    temp = (int *)malloc(n * sizeof(int));
    if (temp == NULL) {
        return 0;
    }

    count = merge_sort_range(data, temp, 0, n - 1, n, recursive_file);
    free(temp);

    return count;
}

static size_t partition_range(
    int data[],
    size_t low,
    size_t high,
    unsigned long long *count
)
{
    int pivot = data[high];
    size_t i = low;

    for (size_t j = low; j < high; ++j) {
        ++(*count);
        if (data[j] <= pivot) {
            swap_int(&data[i], &data[j]);
            ++i;
        }
    }

    swap_int(&data[i], &data[high]);
    return i;
}

static unsigned long long quick_sort_range(
    int data[],
    size_t low,
    size_t high,
    size_t original_n,
    FILE *recursive_file
)
{
    unsigned long long count = 0;
    size_t pivot_index;

    if (low >= high) {
        return 0;
    }

    record_sub_problem(recursive_file, "quick", original_n, high - low + 1);

    pivot_index = partition_range(data, low, high, &count);

    if (pivot_index > low) {
        count += quick_sort_range(data, low, pivot_index - 1, original_n, recursive_file);
    }

    if (pivot_index < high) {
        count += quick_sort_range(data, pivot_index + 1, high, original_n, recursive_file);
    }

    return count;
}

unsigned long long quick_sort(int data[], size_t n, FILE *recursive_file)
{
    if (n < 2) {
        return 0;
    }

    return quick_sort_range(data, 0, n - 1, n, recursive_file);
}
