*This project has been created as part of the 42 curriculum by ateora.*

# ft_printf

## Description

`ft_printf` is a small C library that reimplements the mandatory part of the
standard `printf` function. It writes formatted output to standard output and
returns the number of characters written. Supported conversions are `%c`,
`%s`, `%p`, `%d`, `%i`, `%u`, `%x`, `%X`, and `%%`. Field widths, flags,
precision, and other bonus features are intentionally not implemented.

## Instructions

Build the static library at the project root:

```sh
make
```

Include `ft_printf.h` and link `libftprintf.a` when compiling a program:

```sh
cc -Wall -Wextra -Werror main.c -L. -lftprintf -o program
```

Use `make clean` to remove object files, `make fclean` to remove all generated
files, or `make re` to rebuild from scratch.

## Algorithm and data structures

The implementation scans the format string once from left to right. Ordinary
characters are written immediately. At a `%`, it dispatches the next character
to the matching conversion routine and reads exactly the corresponding
argument from a `va_list`. This uses constant auxiliary space and needs no
format-token array or output buffer; output is not buffered, in keeping with
the assignment.

Strings and characters are emitted through a small write helper that tracks
the number of bytes and reports write errors. Integer conversions use repeated
division and remainder by the selected base. The base-output routine recurses
to emit the most significant digit first, so it avoids allocating a temporary
digit array. Signed decimal conversion computes the magnitude without
negating the minimum signed integer directly. Pointer values are emitted as
lowercase hexadecimal with a `0x` prefix; a null pointer is printed as `(nil)`.
The return value accumulates every successfully emitted character, or is `-1`
if output fails.

## Resources

- The `ft_printf` subject, version 12.1.
- `printf(3)` and `stdarg(3)` manual pages for standard formatting and variadic
  argument handling.
- The C `write(2)` manual page for output behavior.

AI (Copilot) was used to help inspect the assignment requirements, draft the
implementation and README, and identify useful validation cases. The resulting
code was reviewed against the subject and tested locally; no external
implementation was copied.
