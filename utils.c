#include "utils.h"

#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#ifdef _WIN32
#include <direct.h>
#endif

int ensure_directory(const char *path)
{
#ifdef _WIN32
    if (_mkdir(path) == 0 || errno == EEXIST) {
        return 0;
    }
#else
    if (mkdir(path, 0755) == 0 || errno == EEXIST) {
        return 0;
    }
#endif

    return -1;
}

int *generate_random_array(size_t n, unsigned int seed)
{
    int *data = (int *)malloc(n * sizeof(int));

    if (data == NULL) {
        return NULL;
    }

    srand(seed);
    for (size_t i = 0; i < n; ++i) {
        data[i] = rand();
    }

    return data;
}

int *copy_array(const int source[], size_t n)
{
    int *target = (int *)malloc(n * sizeof(int));

    if (target == NULL) {
        return NULL;
    }

    memcpy(target, source, n * sizeof(int));
    return target;
}

int is_sorted(const int data[], size_t n)
{
    if (n < 2) {
        return 1;
    }

    for (size_t i = 1; i < n; ++i) {
        if (data[i - 1] > data[i]) {
            return 0;
        }
    }

    return 1;
}
