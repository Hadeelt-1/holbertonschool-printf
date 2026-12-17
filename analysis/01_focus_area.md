# 01 - Focus Area Selection

## Selected focus area
**Format String Parsing & Specifier Resolution**
(My teammate selected Error Handling & Edge Cases, so our areas do not overlap.)

## Why it matters in this implementation
- **Entry point:** every character goes through the loop in `_printf.c` (lines 49-64).
  A parsing bug affects every specifier.
- **Parsing controls the `va_list`:** each specifier reads one argument. If the parser
  misreads the format, the next `va_arg` reads the wrong argument with the wrong type.
  This is undefined behavior and can crash the program.
- **Minimal parser:** it reads only one character after `%`. This matters for formats
  like `%5d`, `% d`, `%ld` and `abc%`.
- **Dispatch design:** `handle_specifier` uses an `if` chain, a good place to test if the
  AI separates style opinions from real technical problems.

## Scope
- **Deep:** `_printf` loop, `%` detection, lone `%`, unknown specifiers, dispatch,
  return value, argument order.
- **High level only:** number conversion, base printing, `write`, memory.
