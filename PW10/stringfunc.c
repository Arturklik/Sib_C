#include <stdio.h>
#include <stdlib.h>
#include "stringfunc.h"

#define UNICODE_LIMIT 0x110000

static int read_symbol(int *symbol)
{
    int first = getchar();
    int value, remaining, minimum;

    if (first == EOF)
        return ferror(stdin) ? -1 : 0;

    if (first < 0x80)
    {
        *symbol = first;
        return 1;
    }

    if (first >= 0xC2 && first <= 0xDF)
    {
        value = first & 0x1F;
        remaining = 1;
        minimum = 0x80;
    }
    else if (first >= 0xE0 && first <= 0xEF)
    {
        value = first & 0x0F;
        remaining = 2;
        minimum = 0x800;
    }
    else if (first >= 0xF0 && first <= 0xF4)
    {
        value = first & 0x07;
        remaining = 3;
        minimum = 0x10000;
    }
    else
        return -1;

    for (int i = 0; i < remaining; i++)
    {
        int byte = getchar();

        if (byte < 0x80 || byte > 0xBF)
            return -1;
        value = (value << 6) | (byte & 0x3F);
    }

    if (value < minimum || value >= UNICODE_LIMIT ||
        (value >= 0xD800 && value <= 0xDFFF))
        return -1;

    *symbol = value;
    return 1;
}

static void copy_symbols(int *destination, const int *source, size_t length)
{
    for (size_t i = 0; i < length; i++)
        destination[i] = source[i];
}

static int *read_text(size_t *length)
{
    size_t capacity = 256;
    int *text = malloc(capacity * sizeof *text);
    int symbol, status;

    if (text == NULL)
        return NULL;

    *length = 0;
    while ((status = read_symbol(&symbol)) == 1)
    {
        if (*length == capacity)
        {
            if (capacity > ((size_t)-1 / sizeof *text) / 2)
            {
                free(text);
                return NULL;
            }

            capacity *= 2;
            int *larger = malloc(capacity * sizeof *text);

            if (larger == NULL)
            {
                free(text);
                return NULL;
            }

            copy_symbols(larger, text, *length);
            free(text);
            text = larger;
        }

        text[*length] = symbol;
        (*length)++;
    }

    if (status == -1)
    {
        free(text);
        return NULL;
    }

    return text;
}

static int utf8_bytes(int symbol, unsigned char bytes[4])
{
    if (symbol < 0x80)
    {
        bytes[0] = symbol;
        return 1;
    }
    if (symbol < 0x800)
    {
        bytes[0] = 0xC0 | (symbol >> 6);
        bytes[1] = 0x80 | (symbol & 0x3F);
        return 2;
    }
    if (symbol < 0x10000)
    {
        bytes[0] = 0xE0 | (symbol >> 12);
        bytes[1] = 0x80 | ((symbol >> 6) & 0x3F);
        bytes[2] = 0x80 | (symbol & 0x3F);
        return 3;
    }

    bytes[0] = 0xF0 | (symbol >> 18);
    bytes[1] = 0x80 | ((symbol >> 12) & 0x3F);
    bytes[2] = 0x80 | ((symbol >> 6) & 0x3F);
    bytes[3] = 0x80 | (symbol & 0x3F);
    return 4;
}

static void print_symbol(int symbol)
{
    unsigned char bytes[4];
    int count = utf8_bytes(symbol, bytes);

    for (int i = 0; i < count; i++)
        putchar(bytes[i]);
}

static void print_symbols(const int *text, size_t length)
{
    for (size_t i = 0; i < length; i++)
        print_symbol(text[i]);
}

/* Буквы: А–Я, а–я, Ё, ё и латиница A–Z, a–z. Остальные алфавиты — разделители слов. */
static int is_letter(int symbol)
{
    return (symbol >= 'A' && symbol <= 'Z') ||
           (symbol >= 'a' && symbol <= 'z') ||
           (symbol >= 0x0410 && symbol <= 0x044F) ||
           symbol == 0x0401 || symbol == 0x0451;
}

static int is_digit(int symbol)
{
    return symbol >= '0' && symbol <= '9';
}

static int is_space(int symbol)
{
    return symbol == ' ' || symbol == '\t' || symbol == '\n' || symbol == '\r';
}

static size_t find_symbol(const int *text, size_t length, int symbol)
{
    for (size_t i = 0; i < length; i++)
    {
        if (text[i] == symbol)
            return i;
    }

    return length;
}

/* Задача 1: частоты по возрастанию кода Unicode.
   Прочие управляющие коды U+0000–U+001F и U+007F–U+009F выводятся как U+XXXX. */
int print_frequencies(void)
{
    static size_t counts[UNICODE_LIMIT];
    size_t length;
    int *text = read_text(&length);

    if (text == NULL)
        return IO_ERROR;

    for (size_t i = 0; i < length; i++)
        counts[text[i]]++;

    for (int symbol = 0; symbol < UNICODE_LIMIT; symbol++)
    {
        if (counts[symbol] == 0)
            continue;

        if (symbol == '\n')
            fputs("\\n", stdout);
        else if (symbol == '\t')
            fputs("\\t", stdout);
        else if (symbol == '\r')
            fputs("\\r", stdout);
        else if (symbol < 0x20 || (symbol >= 0x7F && symbol <= 0x9F))
            printf("U+%04X", (unsigned int)symbol);
        else
            print_symbol(symbol);

        printf("\t%zu\n", counts[symbol]);
    }

    free(text);
    return OK;
}

/* Задача 2/8: добавить точки и вывести их количество.
   Точки ставятся перед хвостовыми пробелами, строка только из пробельных
   символов сохраняется. Если последний '\n' отсутствует, он отделяет счётчик. */
int add_periods(void)
{
    size_t length, start = 0, added = 0;
    int *text = read_text(&length);

    if (text == NULL)
        return IO_ERROR;

    while (start < length)
    {
        size_t end = start + find_symbol(text + start, length - start, '\n');
        size_t tail = end;

        while (tail > start && is_space(text[tail - 1]))
            tail--;

        print_symbols(text + start, tail - start);
        if (tail > start && text[tail - 1] != '.')
        {
            putchar('.');
            added++;
        }
        print_symbols(text + tail, end - tail);
        putchar('\n');

        if (end == length)
            break;
        start = end + 1;
    }

    printf("%zu\n", added);
    free(text);
    return OK;
}

/* Задача 3/10: заменить все повторные вхождения букв внутри слова на '-'.
   Регистр учитывается, цифры остаются в слове. «программа» -> «прог-ам--». */
int replace_repeated_letters(void)
{
    size_t length, seen_count = 0;
    int seen[118];
    int *text = read_text(&length);

    if (text == NULL)
        return IO_ERROR;

    for (size_t i = 0; i < length; i++)
    {
        int symbol = text[i];

        if (is_letter(symbol))
        {
            if (find_symbol(seen, seen_count, symbol) < seen_count)
                symbol = '-';
            else
            {
                seen[seen_count] = symbol;
                seen_count++;
            }
        }
        else if (!is_digit(symbol))
            seen_count = 0;

        print_symbol(symbol);
    }

    free(text);
    return OK;
}

/* Задача 4/6: заменить буквы битами всех их байтов UTF-8.
   Каждый байт печатается от старшего бита к младшему, по 8 бит. */
int print_letter_bits(void)
{
    size_t length;
    int *text = read_text(&length);

    if (text == NULL)
        return IO_ERROR;

    for (size_t i = 0; i < length; i++)
    {
        int symbol = text[i];

        if (is_letter(symbol))
        {
            unsigned char bytes[4];
            int count = utf8_bytes(symbol, bytes);

            for (int j = 0; j < count; j++)
            {
                for (int bit = 7; bit >= 0; bit--)
                    putchar('0' + ((bytes[j] >> bit) & 1));
            }
        }
        else
            print_symbol(symbol);
    }

    free(text);
    return OK;
}
