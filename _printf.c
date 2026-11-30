#include "main.h"

/**
 * handle_specifier - calls the right function for a conversion specifier
 * @spec: the conversion specifier character
 * @args: pointer to the list of arguments
 *
 * Return: number of characters printed
 */
int handle_specifier(char spec, va_list *args)
{
	if (spec == 'c')
		return (print_char(args));
	if (spec == 's')
		return (print_string(args));
	if (spec == '%')
		return (_putchar('%'));
	if (spec == 'd' || spec == 'i')
		return (print_int(args));
	if (spec == 'b')
		return (print_binary(args));
	if (spec == 'u')
		return (print_unsigned(args));
	if (spec == 'o')
		return (print_octal(args));
	if (spec == 'x')
		return (print_hex(args));
	if (spec == 'X')
		return (print_hex_upper(args));
	_putchar('%');
	_putchar(spec);
	return (2);
}

/**
 * _printf - produces output according to a format
 * @format: character string composed of zero or more directives
 *
 * Return: number of characters printed, or -1 on error
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i = 0, count = 0;

	if (format == NULL)
		return (-1);
	va_start(args, format);
	while (format[i])
	{
		if (format[i] == '%')
		{
			i++;
			if (format[i] == '\0')
			{
				va_end(args);
				return (-1);
			}
			count += handle_specifier(format[i], &args);
		}
		else
			count += _putchar(format[i]);
		i++;
	}
	va_end(args);
	return (count);
}
