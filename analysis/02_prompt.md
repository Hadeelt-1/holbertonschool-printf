# 02 - AI Prompt (verbatim)

**AI tool used:** Gemini
**Input:** the prompt below, followed by the full content of `main.h`, `_printf.c`,
`print_functions.c`, `print_numbers.c` and `print_bases.c` with line numbers.

```
You are reviewing a C implementation of printf written by students
at Holberton School. Act as a code reviewer only.

Constraints of the original project:
- C89 (gnu89), compiled with -Wall -Werror -Wextra -pedantic
- Only write(), va_start/va_arg/va_end, malloc/free allowed
- Betty style: max 40 lines per function, max 5 functions per file
- Required specifiers: c, s, %, d, i, b, u, o, x, X

Give feedback on:
1. Code structure and readability
2. Logical correctness
3. Memory safety and low-level concerns
4. Edge cases and undefined behavior
5. Efficiency and architectural decisions

Pay special attention to format string parsing and specifier
resolution: how the loop reads the format, how specifiers are
detected and dispatched, and what happens with malformed formats.

For every issue, cite the file and line, and say how confident
you are. Do NOT rewrite, optimize, or fix the code.
```
