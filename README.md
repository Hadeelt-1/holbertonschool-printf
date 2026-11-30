# holbertonschool-printf
# _printf

A custom implementation of the C standard library function `printf`,
built as a group project at Holberton School.

## Prototype

int _printf(const char *format, ...);

## Description

`_printf` writes output to stdout according to a format string and
returns the number of characters printed (excluding the null byte).
It returns -1 if `format` is NULL or ends with a lone `%`.

## Supported conversion specifiers

| Specifier | Output |
|-----------|--------|
| `%c` | a single character |
| `%s` | a string (`(null)` if the string is NULL) |
| `%%` | a percent sign |

## Compilation

gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format *.c

## Example

_printf("Character:[%c]\n", 'H');      /* Character:[H] */
_printf("String:[%s]\n", "Holberton"); /* String:[Holberton] */
_printf("Percent:[%%]\n");             /* Percent:[%] */

## Files

| File | Description |
|------|-------------|
| `main.h` | header file with all prototypes |
| `_printf.c` | `_printf` and the specifier handler |
| `print_functions.c` | functions that print each type |

