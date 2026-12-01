/* ENCODING: UTF-8 */
/* Строка таблицы: 2. Первая строка входного корпуса до '\n' содержит 0 слов. */
#include <stdio.h>
#include "stringfunc.h"

static size_t text_length(const char *text)
{
    size_t length = 0;

    while (text[length] != '\0')
        length++;

    return length;
}

static int same_route(const char *route, const char *expected)
{
    size_t length = text_length(route);

    if (length != text_length(expected))
        return 0;

    for (size_t i = 0; i < length; i++)
    {
        if (route[i] != expected[i])
            return 0;
    }

    return 1;
}

int main(int argc, char *argv[])
{
    int result;

    if (argc != 2)
    {
        fputs("Используйте: ./main <маршрут> < input > output\n"
              "Маршруты: 1, 2/8, 3/10, 4/6.\n", stderr);
        return ARGUMENT_ERROR;
    }

    if (same_route(argv[1], "1"))
        result = print_frequencies();
    else if (same_route(argv[1], "2/8"))
        result = add_periods();
    else if (same_route(argv[1], "3/10"))
        result = replace_repeated_letters();
    else if (same_route(argv[1], "4/6"))
        result = print_letter_bits();
    else
    {
        fputs("Маршрут не входит в вариант.\n", stderr);
        return ROUTE_ERROR;
    }

    if (result != OK)
        fputs("Ошибка чтения UTF-8 или выделения памяти.\n", stderr);
    else if (fflush(stdout) == EOF || ferror(stdout))
    {
        fputs("Ошибка записи результата.\n", stderr);
        return IO_ERROR;
    }

    return result;
}
