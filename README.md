*This project has been created as part of the 42 curriculum by aliissa.*

# get_next_line

## Description

`get_next_line` is a C function that returns one line at a time from a file descriptor. Each call to `get_next_line(fd)` returns the next line, including its trailing `\n` if there is one. It returns `NULL` when there is nothing left to read or when an error occurs.

The goal of the project is to learn about static variables, file descriptors, dynamic memory management and buffered reading with `read()`.

### How it works

The function keeps a static buffer (the "stash") that holds data already read from the file descriptor but not yet returned.

1. If the stash already contains a newline, a line can be returned immediately with no further reading.
2. Otherwise, `read()` is called repeatedly with `BUFFER_SIZE` bytes at a time. Each chunk is appended to the stash until a newline appears or the end of the file is reached.
3. The line is extracted from the stash and returned. The remaining data is kept in the stash for the next call.
4. At end of file, or on a read error, the stash is freed and `NULL` is returned.

### Bonus: several file descriptors

The bonus version keeps a separate stash for each open file descriptor. Calls to `get_next_line` can therefore be interleaved between several files without losing or mixing data: each descriptor continues from where its own last call stopped. The reading and growth logic described below is the same, applied to the stash that belongs to the given descriptor.

### Design choice: amortized buffer growth

A straightforward implementation joins the stash with each new chunk by allocating a new string, copying both parts and freeing the old one. With a small `BUFFER_SIZE`, a long line then costs one allocation and one copy per read.

This version tracks three separate values while reading:

- the **length** of the data currently in the stash,
- the **capacity** of the allocated buffer,
- the **required size** for the next append (length + bytes read + 1).

The stash is reallocated only when the required size does not fit in the current capacity. The capacity is then doubled until it fits, so the number of allocations for a long line grows logarithmically with its size rather than linearly with the number of reads.

The capacity is a local variable of the reading loop, not a static one. It only needs to live for one call of the reading function, because the stash is rebuilt at an exact size after each returned line.

## Instructions

### Files

| File | Content |
| --- | --- |
| `get_next_line.c` | `get_next_line` and its main helpers |
| `get_next_line_utils.c` | String helpers |
| `get_next_line.h` | Prototypes and the default `BUFFER_SIZE` |
| `get_next_line_bonus.c` | Bonus: same function, handling several file descriptors |
| `get_next_line_utils_bonus.c` | Bonus: string helpers |
| `get_next_line_bonus.h` | Bonus: prototypes and the default `BUFFER_SIZE` |

### Compilation

The function must be compiled together with your own `main` and with a `BUFFER_SIZE` value:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

If `BUFFER_SIZE` is not defined at compile time, the header defaults it to 42.

To compile the bonus version, use the `_bonus` files instead:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c
```

### Usage

```c
#include "get_next_line.h"

int fd = open("file.txt", O_RDONLY);
char *line;

while ((line = get_next_line(fd)) != NULL)
{
    /* use line */
    free(line);
}
close(fd);
```

The caller is responsible for freeing every returned line.

### Testing

Test with several buffer sizes, including extreme values, for example `1`, `42` and `10000000`. Also check:

- an empty file,
- a file with no trailing newline,
- a file made only of newlines,
- a single very long line,
- an invalid file descriptor,
- for the bonus: alternating calls between two or more open file descriptors, and one of them reaching end of file before the others.

Run the tests under Valgrind to check for leaks and invalid memory accesses.

### Limitations

- The mandatory version handles one file descriptor at a time, since it has a single static stash. The bonus version removes this limitation.
- The stash is handled as a null-terminated string, so a file containing `\0` bytes is not supported.

## Resources

- `man 2 read`, `man 3 malloc`, `man 3 free`, `man 2 open`
- Documentation on static variables and file descriptors in C
- The 42 project subject for `get_next_line`
- Community testers used to check edge cases and leaks

### Use of AI

AI was used as a reviewer and tutor during the optimization of this project: reviewing the code, pointing out bugs, and discussing the design of the buffer growth (length versus capacity). The code itself was written and debugged by the author.