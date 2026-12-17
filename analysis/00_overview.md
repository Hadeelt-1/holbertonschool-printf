# 00 - Codebase Confirmation and Global Understanding

## Codebase analyzed
Our own team implementation of `_printf` (Holberton printf project, 100% completed).
The code was **not modified**. Only documentation and test files were added.

## Files
| File | Responsibility |
|------|----------------|
| `main.h` | Include guard, `<stdarg.h>`, `<unistd.h>`, all prototypes |
| `_printf.c` | `_printf` (main loop) and `handle_specifier` (dispatch) |
| `print_functions.c` | `_putchar` (only `write` call), `%c`, `%s` |
| `print_numbers.c` | `%d`, `%i`, `%u`, recursive `print_unsigned_number` |
| `print_bases.c` | Generic recursive `print_base` for `%b`, `%o`, `%x`, `%X` |

## Overall architecture
```
_printf(format, ...)
  |-- normal character -> _putchar -> write(1, &c, 1)
  `-- '%' + spec       -> handle_specifier(spec, &args)
                            |-- c, s, %    -> print_functions.c
                            |-- d, i, u    -> print_numbers.c
                            |-- b, o, x, X -> print_bases.c
                            `-- unknown    -> prints '%' and spec, returns 2
```

1. `_printf` returns -1 if `format` is NULL.
2. It walks the string one character at a time.
3. On `%` it reads exactly **one** next character and sends it to `handle_specifier`.
4. A lone `%` at the end returns -1.
5. Every print function returns how many characters it printed; `_printf` adds them.
6. `va_list` is passed **by pointer** (`&args`), so all helpers read from the same list.

## Design decisions
- All output goes through `_putchar`: one `write` per character, no buffer.
- No `malloc` or `free`.
- Numbers are printed with recursion.
- One generic `print_base` serves four specifiers.
- `print_int` uses `-(unsigned int)n`, safe for `INT_MIN`.

## Constraints from the original project
- `gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-format`
- Allowed: `write`, `malloc`, `free`, `va_start`, `va_end`, `va_copy`, `va_arg`
- Betty: max 40 lines per function, max 5 functions per file
- Required specifiers only: `c s % d i b u o x X` (no flags, width, precision, length)

## Known limitations
- README is outdated: it lists only `%c %s %%` and 3 of 5 files.
- The return value of `write` is not checked everywhere.
