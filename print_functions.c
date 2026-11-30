#include "main.h"

/**
 * _putchar - writes a character to stdout
 * @c: the character to print
 *
 * Return: 1 on success, -1 on error
 */
int _putchar(char c)
{
	return (write(1, &c, 1));
}

/**
 * print_char - prints a character from the argument list
 * @args: pointer to the list of arguments
 *
 * Return: number of characters printed
 */
int print_char(va_list *args)
{
	char c = va_arg(*args, int);

	return (_putchar(c));
}

/**
 * print_string - prints a string from the argument list
 * @args: pointer to the list of arguments
 *
 * Return: number of characters printed
 */
int print_string(va_list *args)
{
	char *str = va_arg(*args, char *);
	int count = 0;

	if (str == NULL)
		str = "(null)";
	while (str[count])
	{
		_putchar(str[count]);
		count++;
	}
	return (count);
}
