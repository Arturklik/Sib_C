#ifndef STRINGFUNC_H
#define STRINGFUNC_H

enum
{
    OK = 0,
    IO_ERROR = 1,
    ARGUMENT_ERROR = 2,
    ROUTE_ERROR = 4
};

int print_frequencies(void);
int add_periods(void);
int replace_repeated_letters(void);
int print_letter_bits(void);

#endif
