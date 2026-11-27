*This project has been created as part of the 42 curriculum by zahmamed*
# ft_printf

## Description

**ft_printf** is a reimplementation of the standard C `printf` function.

The goal of this project is to understand variadic functions, formatted output, pointers, recursion, and low-level input/output using the `write` system call.

This project also helped me learn more about how memory and CPU registers work, especially the ABI and the function prologue.

I learned how `va_list` works like a cursor that keeps track of the arguments. Each time we use `va_arg`, the cursor moves to the next argument.

I also learned how to handle the return value of the `write` system call and understand the role of the kernel.

For example, `write` can successfully write all the requested bytes, write only some of them (partial write), or fail and return `-1`.

This project helped me understand these different cases, why errors can happen, and how to handle them correctly.

## Supported Conversions

- `%c` — Character
- `%s` — String
- `%p` — Pointer address
- `%d` / `%i` — Signed decimal integer
- `%u` — Unsigned decimal integer
- `%x` / `%X` — Hexadecimal integer
- `%%` — Percent sign

## Instructions

Compile the library using:

make : This command creates the static library libftprintf.a.
To remove the object files:
-make clean
*-To remove the object files and the library:
-make fclean
*-To rebuild the library from the beginning:
-make re

## Resources

- C manual pages: `man 3 printf`, `man 3 stdarg`, `man 2 write`
- 42 ft_printf subject
- AI was used for theoretical explanations, debugging guidance, and testing suggestions.
