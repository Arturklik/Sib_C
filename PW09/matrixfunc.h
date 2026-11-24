#ifndef MATRIXFUNC_H
#define MATRIXFUNC_H

#include <stddef.h>

int read_choice(char *choice);
int read_int(int *value);
int fill_matrix(int *matptr, size_t rows, size_t cols);
void print_matrix(const int *matptr, size_t rows, size_t cols);

void print_column_sums(const int *matptr, size_t rows, size_t cols);
size_t count_below(const int *matptr, size_t rows, size_t cols, int k);
int sum_column_range(const int *matptr, size_t rows, size_t cols,
                     int k, int m, long long *sum);

#endif
