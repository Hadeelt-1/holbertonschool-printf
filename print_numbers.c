#include "main.h"

/**
 * print_unsigned_number - prints an unsigned number recursively
 * @n: the number to print
 *
 * Return: number of characters printed
 */
int print_unsigned_number(unsigned int n)
{
	int count = 0;

	if (n / 10)
		count += print_unsigned_number(n / 10);
	count += _putchar((n % 10) + '0');
	return (count);
}

/**
 * print_int - prints a signed integer from the argument list
 * @args: pointer to the list of arguments
 *
 * Return: number of characters printed
 */
int print_int(va_list *args)
{
	int n = va_arg(*args, int);
	unsigned int num;
	int count = 0;

	if (n < 0)
	{
		count += _putchar('-');
		num = -(unsigned int)n;
	}
	else
		num = n;
	return (count + print_unsigned_number(num));
}

/**
 * print_unsigned - prints an unsigned int in decimal
 * @args: pointer to the list of arguments
 *
 * Return: number of characters printed
 */
int print_unsigned(va_list *args)
{
	unsigned int n = va_arg(*args, unsigned int);

	return (print_unsigned_number(n));
}
