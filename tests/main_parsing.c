#include <stdio.h>
#include "../main.h"

/**
 * main - tests format string parsing of _printf against printf
 *
 * Return: 0
 */
int main(void)
{
	int a, b;

	a = _printf("1:[%%]\n");
	b = printf("1:[%%]\n");
	printf("ret %d | %d\n\n", a, b);
	a = _printf("2:[%r]\n");
	b = printf("2:[%r]\n");
	printf("ret %d | %d\n\n", a, b);
	a = _printf("3:[%5d]\n", 42);
	b = printf("3:[%5d]\n", 42);
	printf("ret %d | %d\n\n", a, b);
	a = _printf("4:[% d]\n", 42);
	b = printf("4:[% d]\n", 42);
	printf("ret %d | %d\n\n", a, b);
	a = _printf("5:[%ld]\n", 42L);
	b = printf("5:[%ld]\n", 42L);
	printf("ret %d | %d\n\n", a, b);
	a = _printf("6:[%c%s%d]\n", 'H', "ol", 7);
	b = printf("6:[%c%s%d]\n", 'H', "ol", 7);
	printf("ret %d | %d\n\n", a, b);
	fflush(stdout);
	a = _printf("7:[abc%");
	printf("\nret %d\n", a);
	return (0);
}
