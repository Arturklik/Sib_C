#include "matrixfunc.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

static int read_line(char *line, size_t capacity)
{
    size_t length = 0;
    int c;
    int valid = 1;

    while ((c = getchar()) != '\n' && c != EOF)
    {
        if (length + 1 < capacity && c != '\0')
        {
            line[length] = (char)c;
            length++;
        }
        else
            valid = 0;
    }

    if (c == EOF && length == 0 && valid)
        return EOF;

    line[length] = '\0';
    return valid;
}

int read_choice(char *choice)
{
    char line[128], extra;
    int status = read_line(line, sizeof line);

    if (status != 1)
        return status;

    return sscanf(line, " %c %c", choice, &extra) == 1;
}

int read_int(int *value)
{
    char line[128];
    char *end;
    long number;
    int status = read_line(line, sizeof line);

    if (status != 1)
        return status;

    errno = 0;
    number = strtol(line, &end, 10);
    if (end == line || errno == ERANGE || number < INT_MIN || number > INT_MAX)
        return 0;

    while (isspace((unsigned char)*end))
        end++;

    if (*end != '\0')
        return 0;

    *value = (int)number;
    return 1;
}

int fill_matrix(int *matptr, size_t rows, size_t cols)
{
    int status;

    for (size_t i = 0; i < rows; i++)
    {
        for (size_t j = 0; j < cols; j++)
        {
            printf("mat[%zu][%zu]: ", i, j);
            while ((status = read_int(matptr + i * cols + j)) == 0)
                printf("Введите целое число для mat[%zu][%zu]: ", i, j);

            if (status == EOF)
                return EOF;
        }
    }

    return 1;
}

void print_matrix(const int *matptr, size_t rows, size_t cols)
{
    for (size_t i = 0; i < rows; i++)
    {
        for (size_t j = 0; j < cols; j++)
        {
            const int *element = matptr + i * cols + j;

            printf("mat[%zu][%zu] = %d, адрес = %p\n",
                   i, j, *element, (void *)element);
        }
    }
}

void print_column_sums(const int *matptr, size_t rows, size_t cols)
{
    for (size_t j = 0; j < cols; j++)
    {
        long long sum = 0;

        for (size_t i = 0; i < rows; i++)
            sum += *(matptr + i * cols + j);

        printf("Столбец %zu: %lld\n", j, sum);
    }
}

size_t count_below(const int *matptr, size_t rows, size_t cols, int k)
{
    size_t count = 0;

    for (size_t i = 0; i < rows; i++)
    {
        for (size_t j = 0; j < cols; j++)
        {
            if (*(matptr + i * cols + j) < k)
                count++;
        }
    }

    return count;
}

int sum_column_range(const int *matptr, size_t rows, size_t cols,
                     int k, int m, long long *sum)
{
    if (k < 0 || m < k || (size_t)m >= cols)
        return 0;

    *sum = 0;
    for (size_t i = 0; i < rows; i++)
    {
        for (size_t j = (size_t)k; j <= (size_t)m; j++)
            *sum += *(matptr + i * cols + j);
    }

    return 1;
}
