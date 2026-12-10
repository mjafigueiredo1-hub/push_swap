# Libft

*This project was completed as part of the 42 Common Core curriculum.*

# Description

**Libft** is the first project of the 42 Common Core. Its purpose is to create a personal C library by reproducing a collection of functions from the standard C library and developing additional functions that will be useful throughout the curriculum.

The project provides an opportunity to understand how some of the most commonly used C functions work internally, rather than relying on existing implementations. It requires working directly with memory, pointers, strings, dynamic allocation and data structures.

The result is a static library called `libft.a`, containing a collection of reusable functions that can be included in future 42 projects.

The project is divided into three main sections:

- **Part 1 – Libc Functions:** Reimplementation of standard C library functions, using the `ft_` prefix while preserving their expected behaviour.
- **Part 2 – Additional Functions:** Development of extra utilities for string manipulation, memory management, conversions and output operations.
- **Part 3 – Linked Lists:** Implementation of a singly linked list structure and functions to create, access, modify, transform and free its elements.

# Instructions

## Requirements

To compile and use this library, the following tools are required:

- A C compiler (`cc`).
- `make` for project automation.
- `ar` for creating the static library.

## Compilation

Run the following commands from the root directory of the project:

| Command | Description |
|---|---|
| `make` | Compiles the source files and generates `libft.a`. |
| `make clean` | Removes all generated object files (`.o`). |
| `make fclean` | Removes object files and the static library. |
| `make re` | Performs a full clean and recompiles the library. |

All source files are compiled using:

```bash
-Wall -Wextra -Werror
```

These compiler flags enable common warnings and treat them as errors, helping maintain consistent and reliable code.

The Makefile also avoids unnecessary recompilation when no source files have changed.

## Using the Library

To include Libft in another C project, add the library header to your source file:

```c
#include "libft.h"
```

For example:

```c
#include "libft.h"

int main(void)
{
    char *str;

    str = ft_itoa(-42);
    if (!str)
        return (1);
    ft_putendl_fd(str, 1);
    free(str);
    return (0);
}
```

Compile the program by linking it against the static library:

```bash
make
cc -Wall -Wextra -Werror main.c -I. -L. -lft -o program
./program
```

Compiler options:

- `-I.` specifies the directory containing `libft.h`.
- `-L.` specifies the directory where `libft.a` is located.
- `-lft` links the program with the static library.

The linker automatically resolves `-lft` to `libft.a`.

# Library Contents

## Part 1 – Libc Functions

This section contains reimplementations of functions commonly found in the standard C libraries, particularly `<ctype.h>`, `<string.h>` and `<stdlib.h>`.

### Character Checks and Conversions (`<ctype.h>`)

| Function | Description |
|---|---|
| `ft_isalpha` | Checks whether a character is an uppercase or lowercase letter. |
| `ft_isdigit` | Checks whether a character represents a decimal digit (0–9). |
| `ft_isalnum` | Checks whether a character is an alphabetic letter or a digit. |
| `ft_isascii` | Determines whether a value belongs to the ASCII character set (0–127). |
| `ft_isprint` | Checks whether a character is printable, including the space character. |
| `ft_toupper` | Converts a lowercase letter into its uppercase equivalent. |
| `ft_tolower` | Converts an uppercase letter into its lowercase equivalent. |

### Memory Operations (`<string.h>`, `<stdlib.h>`)

| Function | Description |
|---|---|
| `ft_memset` | Fills a memory area with a specified byte value. |
| `ft_bzero` | Sets a given number of bytes to zero. |
| `ft_memcpy` | Copies a specified number of bytes between memory areas that must not overlap. |
| `ft_memmove` | Copies bytes between memory areas, including when the source and destination overlap. |
| `ft_memchr` | Searches for a specific byte within a memory area. |
| `ft_memcmp` | Compares two memory areas byte by byte. |
| `ft_calloc` | Allocates memory for an array and initializes all allocated bytes to zero. |

### String Operations (`<string.h>`, `<stdlib.h>`)

| Function | Description |
|---|---|
| `ft_strlen` | Calculates the length of a string, excluding the terminating null character. |
| `ft_strlcpy` | Copies a string into a destination buffer with a specified size limit. |
| `ft_strlcat` | Appends a string to another while respecting the destination buffer size. |
| `ft_strchr` | Locates the first occurrence of a character in a string, including the terminating null character. |
| `ft_strrchr` | Locates the last occurrence of a character in a string. |
| `ft_strncmp` | Compares two strings up to a specified number of characters. |
| `ft_strnstr` | Searches for a substring within a string, limited to a specified length. |
| `ft_strdup` | Creates a newly allocated duplicate of an existing string. |
| `ft_atoi` | Converts the initial numeric portion of a string into an integer. |

## Part 2 – Additional Functions

This section introduces functions that extend the functionality of the library and provide useful operations for handling strings, conversions and output.

| Function | Description |
|---|---|
| `ft_substr` | Creates a new string containing a portion of another string, starting at a specified index and limited by a maximum length. |
| `ft_strjoin` | Allocates and returns a new string formed by joining two strings. |
| `ft_strtrim` | Produces a copy of a string with specified characters removed from both ends. |
| `ft_split` | Divides a string into an array of strings using a chosen delimiter. The resulting array is terminated by `NULL`. |
| `ft_itoa` | Converts an integer into its string representation, including negative values and `INT_MIN`. |
| `ft_strmapi` | Creates a new string by applying a function to each character, passing its index as an argument. |
| `ft_striteri` | Iterates through a string and applies a function to each character, allowing the original string to be modified. |
| `ft_putchar_fd` | Writes a single character to a specified file descriptor. |
| `ft_putstr_fd` | Outputs a string to a specified file descriptor. |
| `ft_putendl_fd` | Writes a string followed by a newline to a specified file descriptor. |
| `ft_putnbr_fd` | Converts and writes an integer to a specified file descriptor. |

## Part 3 – Linked List Functions

The final section focuses on linked lists, a fundamental data structure in C.

The project uses a singly linked list, where each element stores a pointer to its content and a reference to the next element.

The structure is defined in `libft.h` as follows:

```c
typedef struct s_list
{
    void            *content;
    struct s_list   *next;
}   t_list;
```

The `content` field uses `void *`, allowing each node to store data of different types. The `next` field connects one node to the following node.

Memory management is handled through function pointers, such as `del`, allowing the library to work with different types of content without depending on their specific implementation.

### Linked List Functions

| Function | Description |
|---|---|
| `ft_lstnew` | Allocates and initializes a new node with the provided content. |
| `ft_lstadd_front` | Inserts a node at the beginning of the list. |
| `ft_lstadd_back` | Appends a node to the end of the list. |
| `ft_lstsize` | Counts and returns the total number of nodes. |
| `ft_lstlast` | Returns a pointer to the final node in the list. |
| `ft_lstdelone` | Deletes one node, freeing its content through the provided deletion function. |
| `ft_lstclear` | Deletes every node in the list, frees their contents and resets the list pointer to `NULL`. |
| `ft_lstiter` | Applies a given function to the content of every node. |
| `ft_lstmap` | Creates a separate list by applying a function to each node's content, while handling allocation failures and cleaning up allocated memory when necessary. |

# Technical Considerations

During implementation, several important concepts and practices are applied throughout the project:

- **Memory management:** Dynamic memory allocation and deallocation are handled carefully to prevent memory leaks and invalid memory access.
- **Pointer manipulation:** Pointers are used extensively to access and modify memory, pass data between functions and manage linked list nodes.
- **Unsigned character access:** Memory operations work with byte-level access through `unsigned char *`, allowing memory to be handled independently of the original data type.
- **Allocation failure handling:** Functions that allocate memory must check whether the allocation was successful and return `NULL` when necessary.
- **String termination:** Newly created strings must reserve space for the terminating `'\0'` character.
- **Integer limits:** Special attention is given to negative numbers and integer limits, particularly when handling `INT_MIN` in conversion functions.
- **Linked list management:** Functions that modify the beginning of a list use pointers to pointers (`t_list **`) when necessary, allowing changes to the original list head.
- **Code organization:** Functions are separated into individual source files, with helper functions declared as `static` when they are only needed locally.
- **Compilation rules:** The Makefile organizes the compilation process and generates the static library.

# Learning Outcomes

Working on Libft provides practical experience with several essential aspects of C programming:

- Understanding how standard library functions operate internally.
- Developing confidence with pointers and memory addresses.
- Managing dynamic memory and preventing memory leaks.
- Handling strings and raw memory safely.
- Understanding the relationship between arrays, pointers and null termination.
- Working with function pointers and generic data through `void *`.
- Building and manipulating linked data structures.
- Organizing a C project using header files, source files and Makefiles.
- Improving debugging skills and understanding compiler warnings.

# Resources

The following references can be useful when studying the behaviour of standard C functions and understanding the tools used throughout the project.

### Documentation and References

- [Linux Manual Pages](https://man7.org/linux/man-pages/) — Documentation for standard functions and system calls.
- [cppreference – C Library](https://en.cppreference.com/w/c) — Detailed reference for the C language and standard library.
- [GNU Make Manual](https://www.gnu.org/software/make/manual/) — Documentation about Makefiles and build automation.
- [Valgrind Documentation](https://valgrind.org/docs/manual/) — Tools for detecting memory errors and memory leaks.
- [The C Programming Language](https://en.wikipedia.org/wiki/The_C_Programming_Language) — Brian W. Kernighan and Dennis M. Ritchie.

### Development and Testing

Testing is an important part of the project. Each function should be checked with different inputs, including edge cases, empty strings, invalid allocation scenarios and boundary values.

Memory checking tools and external testers can also help identify problems that may not be immediately visible during normal execution.

# Use of AI

AI tools were used as a supplementary resource during the development of this project, mainly to support learning and understanding of C programming concepts.

Their use included:

- **Concept clarification:** Understanding pointers, memory allocation, string manipulation and linked lists.
- **Debugging support:** Analysing errors, interpreting compiler messages and investigating unexpected test results.
- **Testing assistance:** Discussing test cases and identifying possible edge cases.
- **Documentation:** Assisting with the preparation and organization of this README.

The implementation and development of the library were carried out as part of my own learning process.

---

*Libft is a foundational project that reinforces the fundamentals of C programming and provides a reusable library for future projects within the 42 curriculum.*
