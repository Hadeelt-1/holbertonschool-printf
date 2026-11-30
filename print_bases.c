#include "main.h"

/**
 * print_base - prints an unsigned number in a given base
 * @n: the number to print
 * @base: the base to convert to
 * @digits: the characters used for each digit of the base
 *
 * Return: number of characters printed
 */
int print_base(unsigned int n, unsigned int base, char *digits)
{
	int count = 0;

	if (n / base)
		count += print_base(n / base, base, digits);
	count += _putchar(digits[n % base]);
	return (count);
}

/**
 * print_binary - prints an unsigned int in binary
 * @args: pointer to the list of arguments
 *
 * Return: number of characters printed
 */
int print_binary(va_list *args)
{
	unsigned int n = va_arg(*args, unsigned int);

	return (print_base(n, 2, "01"));
}
