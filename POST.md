# I Asked an AI to Review My C Code. Here Is What It Missed.

Published on Medium: https://medium.com/@15797/i-asked-an-ai-to-review-my-c-code-here-is-what-it-missed-d85606a057dc

## 1. Introduction

At Holberton School, my teammate and I built our own version of the C function `printf`. We called it `_printf`. It supports `%c`, `%s`, `%%`, `%d`, `%i`, `%b`, `%u`, `%o`, `%x` and `%X`. It prints everything with `write`, and it uses no dynamic memory. The project passed all the checks.

In this project, I did something different. I gave our full code (5 files) to an AI tool, **Gemini**, and asked it to act as a code reviewer.

My goal was not to fix the code. My goal was to review the reviewer. When is the AI right? When is it wrong? And what does it miss?

Repository: https://github.com/Hadeelt-1/holbertonschool-printf

## 2. Focus Area: Format String Parsing

My teammate chose Error Handling. I chose **Format String Parsing & Specifier Resolution**.

I chose it for two reasons:

- **Every character passes through the parser.** The main loop reads the format string one character at a time. When it finds `%`, it sends the next character to a function called `handle_specifier`. A mistake here affects everything.
- **The parser decides which argument is read.** In C, each specifier takes the next argument from the list. If the parser reads the format wrongly, the next specifier takes the wrong argument. This is undefined behavior, and it can crash the program.

## 3. The Prompt

This is the exact prompt I used. I pasted all five files after it, with line numbers.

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

I added the project rules on purpose. Without them, the AI might suggest things the project does not allow.

## 4. Summary of the AI Feedback

Gemini gave a clear and organized review. In short, it said:

- **Parsing:** the loop works correctly. A lone `%` at the end returns -1. An unknown specifier prints `%` and the character.
- **Structure:** the `if` chain could be a `switch` or a table. Some helper functions should not be in the header file.
- **Correctness:** the return value of `write` is not always checked.
- **Memory:** no heap memory, so no leaks. The recursion is safe because it is short. `<stddef.h>` is missing for `NULL`.
- **Edge cases:** `INT_MIN` is handled correctly. A `NULL` string prints `(null)`.
- **Efficiency:** one `write` call for every character is slow for long text.

Every line number it gave was correct. It did not invent anything.

## 5. Critical Evaluation

I did not trust the review blindly. I wrote tests and compared our `_printf` with the real `printf`.

**What Gemini got right**

- It said that an unknown specifier is undefined behavior in standard C. This is true.
- It said the recursion is safe. This is also true: an `unsigned int` has at most 32 binary digits, so the function calls itself at most 32 times.
- It found that errors from `write` are not handled well. I tested this: with the output closed, `_printf("abc")` returns -3 instead of -1.

**What Gemini missed: the most dangerous bug**

Our parser reads only **one** character after `%`. So in `%5d`, it sees `5`, does not know it, and prints `%5` as text. Then it prints `d` as a normal letter. The number is **never read**.

This becomes dangerous when another specifier comes after it:

```c
_printf("[%5d%s]", 42, "hi");
```

The `%5` does not take the number `42`. So `%s` takes `42` and treats it as the address of a string. The program crashes with a **segmentation fault**. I confirmed this with a test.

The prompt asked directly: *"what happens with malformed formats?"* Gemini described the code correctly, but it did not see this result.

**What Gemini missed: a hidden error**

```c
_printf("[% d]", 42);   /* prints [% d] */
printf("[% d]", 42);    /* prints [ 42] */
```

The output is wrong, but **both functions return 8**. A test that checks only the return value will pass. The error is hidden.

**What Gemini did not compare**

For `abc%`, Gemini said the function returns -1. That is correct. But it did not say that our `_printf` already printed `abc` before returning -1. The real `printf` prints nothing.

**Where Gemini was superficial**

- It suggested a `switch` instead of the `if` chain, but did not explain the problem. With 10 cases, both work the same. The real limit is that `handle_specifier` receives only **one character**, so it cannot read ahead. This is the real reason behind the `%5d` bug.
- It warned about a wrong `base` value and about `count` overflowing. Both are only theoretical. The code only uses bases 2, 8 and 16, and overflowing `count` needs more than 2 billion characters.

**Where Gemini was wrong**

- It said helper functions should not be in `main.h`. But our project **requires** all prototypes in `main.h`. Gemini ignored the rules I gave it.
- It said `<stddef.h>` is missing for `NULL`. But on our system `<unistd.h>` already defines `NULL` (POSIX requires it), and the code compiles with all the strict flags without any warning.

## 6. Reflection: AI as a Code Reviewer

**Strengths:**
- It is fast and covers the whole codebase.
- It explains clearly and gives correct line numbers.
- It knows common C rules, like `INT_MIN` and undefined behavior.

**Limitations:**
- It **reads** the code, but it does not **run** it. It found no bug that only appears at runtime.
- It adds theoretical risks that make the review look complete.
- It forgets the project rules, even when they are written in the prompt.

**Risks:**
Every point sounds equally confident, the strong ones and the weak ones. A beginner could believe all of them. In C, a wrong answer that sounds confident is dangerous, because the bugs are silent: the program may print wrong output or crash later.

## 7. Conclusion

I would use an AI reviewer as a **first step**: to get a quick overview and a list of things to check. I would not use it as the **final judge** for C code.

The most important bug in my focus area was not in the AI review. I found it by writing a test and running it.

My lesson: treat the AI like a smart colleague who never runs the code. Listen to it, then test everything.
