[![Elite 1337 rank](https://www.elite-1337.app/api/card/269997.svg?t=RjMELWrQimI8NzY3QcJKIrTps_5FSQiIDXVEZs7pW8o&crt=1)](https://www.elite-1337.app)

_This project has been created as part of the 42 curriculum by ajamlily._

# get_next_line

## Description
Get Next Line is a C project whose goal is to implement a function capable of reading a file descriptor one line at a time. Repeated calls to the function allow the user to read an entire file or the standard input without loading the whole content into memory at once.

The function uses a static variable to preserve unread data between calls and reads data in chunks whose size is defined by BUFFER_SIZE. Each returned line is dynamically allocated and includes the newline character (\n) when present. The project focuses on file descriptors, buffer management, static variables, dynamic memory allocation, and memory-leak prevention.

### Expected Behavior

| Situation | Return value |
|---|---|
| A line ending with `\n` is read | A newly allocated string containing the line and its newline character |
| The final line has no `\n` | A newly allocated string containing the final line, without adding a newline |
| There is nothing left to read | `NULL` |
| A handled read or allocation error occurs | `NULL` |

The caller owns each returned line and must free it when it is no longer needed. This repository contains the mandatory single-file-descriptor implementation; the multi-file-descriptor bonus is not included.

## Function Descriptions

**Entry point and line processing:**

| Function | Description |
|---|---|
| `get_next_line` | Public entry point. Validates the arguments, initializes the static remainder and the temporary read buffer, calls the line-processing helper, frees the read buffer, and returns the next line or `NULL`. |
| `ft_read_line` | Static reading helper. Reads chunks with `read()`, appends them to the saved remainder, and stops when a newline is found, the end of the file is reached, or an error occurs. Returns `1` when a newline is available, `0` at EOF, and `-1` on a handled read or allocation error. |
| `ft_get_line` | Static extraction helper. Searches the remainder for a newline, calls `ft_read_line` when more data is needed, allocates the line to return, and replaces the old remainder with the unread data that follows the newline. At EOF, it returns the remaining text as the final line. |

**String and memory helpers:**

| Function | Description |
|---|---|
| `ft_strlen` | Returns the length of a null-terminated string, excluding its terminating null character. |
| `ft_strchr` | Returns a pointer to the first occurrence of a character in a string, including the terminating null character when searched for, or `NULL` if the character is absent. It is mainly used to locate `\n`. |
| `ft_strcpy` | Internal bounded-copy helper. Copies at most `size - 1` characters, writes a terminating null character, and returns the number of characters copied. Its internal callers provide a nonzero size. |
| `ft_strjoin` | Custom concatenation helper with a third `blen` parameter. Allocates a new string, copies `s1`, then copies up to `blen` characters from `s2`. It is used both to append read chunks and to extract lines or remainders. |
| `ft_free` | Frees the allocation referenced by a `char **`, sets that pointer to `NULL`, and returns `NULL` so it can be used directly on error paths. |

## Instructions

The mandatory files are located at the root of the repository:

```text
get_next_line.c
get_next_line.h
get_next_line_utils.c
```

This repository does not include a Makefile or a `main` function. Compile the source files with your own test program. For example, with `BUFFER_SIZE` set to `42`:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
  get_next_line.c get_next_line_utils.c main.c -o gnl
```

The `-D BUFFER_SIZE=42` option can be omitted to use the default value defined in `get_next_line.h`. Different positive values can be used to test the implementation:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 \
  get_next_line.c get_next_line_utils.c main.c -o gnl
```

Include `get_next_line.h` in the test program. The following example reads from standard input, prints every returned line, and frees each allocation:

```c
#include "get_next_line.h"
#include <stdio.h>

int	main(void)
{
	char	*line;

	line = get_next_line(STDIN_FILENO);
	while (line != NULL)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(STDIN_FILENO);
	}
	return (0);
}
```

Compile and run it with an input file:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
  get_next_line.c get_next_line_utils.c main.c -o gnl
./gnl < example.txt
```

The program prints the content of `example.txt` one line at a time. The same function can be used with a file descriptor returned by `open()`; remember to close that descriptor and to free every returned line.

## Resources

- The 42 **Get Next Line** subject, version 14.3 — mandatory requirements, allowed functions, compilation rules, and README requirements.
- [read(2)](https://man7.org/linux/man-pages/man2/read.2.html) — reading from a file descriptor, return values, and error semantics.
- [open(2)](https://man7.org/linux/man-pages/man2/open.2.html) — opening a file and obtaining a file descriptor.
- [malloc(3)](https://man7.org/linux/man-pages/man3/malloc.3.html) and [free(3)](https://man7.org/linux/man-pages/man3/free.3.html) — dynamic allocation and memory management.
- [Norminette](https://github.com/42School/norminette) — checking compliance with the 42 C coding style.

### AI Usage

## Algorithm and Data Structures

### Algorithm

1. **Validation and initialization**: `get_next_line` checks the file descriptor and `BUFFER_SIZE`. On the first call, it allocates an empty string for the static `remain` pointer. It also allocates a temporary buffer of `BUFFER_SIZE + 1` bytes so that every chunk read by `read()` can be null-terminated.
2. **Searching the saved data**: `ft_get_line` first searches `remain` for a newline. If one is already present, no additional read is necessary and the function proceeds directly to line extraction.
3. **Reading more data**: If no newline is saved, `ft_read_line` calls `read()` and appends each chunk to `remain` with `ft_strjoin`. Reading stops when the latest chunk contains a newline, when `read()` returns `0` at EOF, or when a handled error occurs.
4. **Extracting a complete line**: When a newline is found, `ft_get_line` allocates a string containing all characters through that newline. It then allocates a new remainder containing only the characters after the newline and frees the old remainder. An empty new remainder is freed immediately.
5. **Handling the final line**: If EOF is reached without a newline, the entire saved remainder is returned as the final line and the static pointer is set to `NULL`. If the resulting string is empty, `get_next_line` frees it and returns `NULL`, indicating that there is nothing left to read.
6. **Cleanup**: The temporary read buffer is freed after line processing. The caller must free every non-`NULL` line returned by `get_next_line`.

### Data Structures and Variables

The implementation uses:

- `static char *remain`: preserves the unread, null-terminated content between calls.
- `char *buff`: stores one temporary chunk of at most `BUFFER_SIZE` bytes, plus its null terminator.
- `char *line`: stores the newly allocated line returned to the caller.
- `char *nline`: points to the newline character inside the saved remainder.
- `char *tmp`: temporarily preserves the old remainder address while it is replaced.
- `size_t` variables: track string lengths, copy limits, and allocation sizes.
- `int res`: stores the result of `read()` inside the reading helper.

No custom `struct` is needed for the mandatory version because a single static string is sufficient to preserve the reading state of one file descriptor.

### Justification

A static remainder was chosen because a read chunk can contain a partial line, a complete line, or several lines. Saving the unused portion prevents data loss and avoids reading the same bytes again on the next call.

Reading in `BUFFER_SIZE` chunks allows the same implementation to be tested with very small and very large buffer values. The function returns as soon as a complete line is available instead of waiting to read the whole file.

Separating reading (`ft_read_line`) from extraction (`ft_get_line`) keeps `get_next_line` small and gives each helper one clear responsibility. The custom string helpers centralize allocation, copying, concatenation, and cleanup, which makes the line-processing logic easier to read and maintain.
