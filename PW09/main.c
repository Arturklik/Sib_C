#include <stdio.h>
#include "matrixfunc.h"

#define MAX_SIZE 10

int main(void)
{
    int matrix[MAX_SIZE * MAX_SIZE];
    size_t rows = 0, cols = 0;
    int filled = 0;
    int new_rows, new_cols, k, m, status;
    long long sum;
    char choice;

    while (1)
    {
        puts("\na Задать размер матрицы\n"
             "b Заполнить матрицу\n"
             "c Показать значения и адреса элементов\n"
             "d Вычислить сумму каждого столбца\n"
             "e Посчитать элементы меньше k\n"
             "f Вычислить общую сумму столбцов от k до m\n"
             "g Выход");
        printf("Выберите пункт: ");

        status = read_choice(&choice);
        if (status == EOF)
            break;
        if (status != 1)
        {
            puts("Неверный пункт меню.");
            continue;
        }

        if (choice == 'g')
            break;

        if (choice >= 'b' && choice <= 'f' && rows == 0)
        {
            puts("Сначала задайте размер матрицы.");
            continue;
        }
        if (choice >= 'c' && choice <= 'f' && !filled)
        {
            puts("Сначала заполните матрицу.");
            continue;
        }

        switch (choice)
        {
            case 'a':
                printf("Количество строк (1-%d): ", MAX_SIZE);
                status = read_int(&new_rows);
                if (status == 1)
                {
                    printf("Количество столбцов (1-%d): ", MAX_SIZE);
                    status = read_int(&new_cols);
                }
                if (status == EOF)
                    break;
                if (status != 1 || new_rows < 1 || new_rows > MAX_SIZE ||
                    new_cols < 1 || new_cols > MAX_SIZE)
                    puts("Неверный размер.");
                else
                {
                    rows = (size_t)new_rows;
                    cols = (size_t)new_cols;
                    filled = 0;
                }
                break;

            case 'b':
                status = fill_matrix(matrix, rows, cols);
                if (status == 1)
                    filled = 1;
                break;

            case 'c':
                print_matrix(matrix, rows, cols);
                break;

            case 'd':
                print_column_sums(matrix, rows, cols);
                break;

            case 'e':
                printf("k: ");
                status = read_int(&k);
                if (status == EOF)
                    break;
                if (status != 1)
                    puts("Неверное значение k.");
                else
                    printf("Количество: %zu\n", count_below(matrix, rows, cols, k));
                break;

            case 'f':
                printf("Первый индекс столбца k (0-%zu): ", cols - 1);
                status = read_int(&k);
                if (status == 1)
                {
                    printf("Последний индекс столбца m (0-%zu): ", cols - 1);
                    status = read_int(&m);
                }
                if (status == EOF)
                    break;
                if (status != 1 || !sum_column_range(matrix, rows, cols, k, m, &sum))
                    puts("Неверный диапазон столбцов.");
                else
                    printf("Сумма: %lld\n", sum);
                break;

            default:
                puts("Неверный пункт меню.");
        }

        if (status == EOF)
            break;
    }

    return 0;
}
