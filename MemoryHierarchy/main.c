#include <stdio.h>

#define MEMORY_SIZE 65536
#define L1_KB 128
#define DATA_SIZE (2 * L1_KB * 1024)
#define MODEL_SIZE 128

volatile unsigned char memory[MEMORY_SIZE] = {0};
volatile unsigned char data[DATA_SIZE] = {0};

void print_text(const char text[])
{
    for (int i = 0; text[i] != '\0'; i++)
        putchar(text[i]);
}

void print_code(const char digits[], const char model[], int length)
{
    for (int i = 0; digits[i] != '\0'; i++)
    {
        int digit = digits[i] - '0';
        int key = (unsigned char)model[i % length];
        putchar('0' + (digit + key) % 10);
    }
    putchar('\n');
}

int main(void)
{
    const char home_model[] = "Apple M1 Pro";
    char model[MODEL_SIZE];
    char digits[11];
    int length = 0;
    int same_model = 1;
    int n = 0;
    int c;
    unsigned long long sum = 0;

#ifndef BUFFERED
    setbuf(stdin, NULL);
#endif

    while ((c = getchar()) != '\n' && c != EOF)
    {
        if (c == '\r')
            continue;
        if (length == MODEL_SIZE - 1)
        {
            print_text("Model is too long\n");
            return 1;
        }
        model[length++] = (char)c;
    }
    model[length] = '\0';

    c = getchar();
    while (c == ' ' || c == '\t')
        c = getchar();

    if (c < '0' || c > '9')
    {
        print_text("Enter N from 1 to 100000\n");
        return 1;
    }

    while (c >= '0' && c <= '9')
    {
        n = n * 10 + c - '0';
        if (n > 100000)
            break;
        c = getchar();
    }

    while (c == ' ' || c == '\t' || c == '\r')
        c = getchar();

    if (n < 1 || n > 100000 || (c != '\n' && c != EOF))
    {
        print_text("Enter N from 1 to 100000\n");
        return 1;
    }

    // Этот проход обращается ко всему массиву, который больше L1.
    for (int i = 0; i < DATA_SIZE; i++)
        data[i] = (unsigned char)(i % 256);

    // Сложение нагружает CPU, а записи используют два массива в памяти.
    for (int i = 1; i <= n; i++)
    {
        sum += i;
        memory[i % MEMORY_SIZE] = (unsigned char)(i % 256);
        data[i % DATA_SIZE] = (unsigned char)((sum + i) % 256);
    }

    for (int i = 9; i >= 0; i--)
    {
        digits[i] = '0' + sum % 10;
        sum /= 10;
    }
    digits[10] = '\0';

    int first = 0;
    while (digits[first] == '0' && first < 9)
        first++;

    print_text("Sum: ");
    print_text(digits + first);
    putchar('\n');

    int home_length = sizeof(home_model) - 1;
    if (length != home_length)
        same_model = 0;

    for (int i = 0; same_model && i < length; i++)
    {
        if (model[i] != home_model[i])
            same_model = 0;
    }

    print_text("Home code: ");
    print_code(digits + first, home_model, home_length);

    if (length > 0 && !same_model)
    {
        print_text("Current code: ");
        print_code(digits + first, model, length);
    }

    return 0;
}
