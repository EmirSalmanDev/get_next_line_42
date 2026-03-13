_This project has been created as part of the 42 curriculum by esalman._

<div align="center">
  <a href="https://github.com/EmirSalmanDev/get_next_line_42">
    <img src="https://github.com/ayogun/42-project-badges/blob/main/badges/get_next_linee.png" alt="GET_NEXT_LINE Logo" width="200">
  </a>

  <h1>GET_NEXT_LINE</h1>

  <p>
    <b>Read a file descriptor line by line — like a civilized person.</b>
  </p>

  <p>
    <img alt="42 badge" src="https://img.shields.io/badge/42-Project-black?style=for-the-badge" />
    <img alt="Language C" src="https://img.shields.io/badge/Language-C-blue?style=for-the-badge&logo=c" />
    <img alt="Score" src="https://img.shields.io/badge/Score-100-success?style=for-the-badge" />
  </p>
</div>

---


## Description

**get_next_line** is a C library function that reads a file descriptor line by line and returns each line on every call.
The goal of this project is to implement a robust, memory-safe, and efficient line-reading function using low-level system calls (`read`) while learning and applying the concept of **static variables** in C.

This project is part of the 42 School curriculum and focuses on:

* File descriptor management
* Buffer handling
* Dynamic memory management
* Static variable usage
* Modular C design

## Features

* Reads input **line by line**
* Supports dynamic `BUFFER_SIZE`
* Works with files and `stdin`
* Memory-safe implementation
* Efficient buffer concatenation
* Proper newline (`\n`) handling

## Project Structure

```
get_next_line.c
get_next_line_utils.c
get_next_line.h
Makefile
```

## Algorithm Explanation

The implementation is based on a **static stash buffer** strategy:

1. A static variable (`static_stash`) stores leftover data between function calls.
2. Data is read from the file descriptor into a buffer of size `BUFFER_SIZE`.
3. The buffer is appended to the stash using `ft_strjoin`.
4. Reading continues until a `\n` character is found or EOF is reached.
5. The stash is split into:

   * A line to return
   * Remaining data to keep for the next call
6. Memory is freed properly to prevent leaks.

### Flow:

```
read(fd) -> buffer -> stash
stash -> split -> line + remaining stash
return line
```

This ensures:

* Minimal reading
* No full-file buffering
* Efficient memory usage
* Correct behavior for any BUFFER_SIZE

## Instructions

### Compilation

```bash
make
```

### Custom BUFFER_SIZE

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c
```

### Usage Example

```c
int fd = open("file.txt", O_RDONLY);
char *line;

while ((line = get_next_line(fd)))
{
    printf("%s", line);
    free(line);
}
close(fd);
```

## Makefile Rules

* `make`        → build library
* `make clean`  → remove object files
* `make fclean` → remove objects + library
* `make re`     → rebuild project

## Technical Choices

* Static memory model for persistent buffer
* Modular utility design (`_utils.c`)
* Defensive memory allocation
* Norm-compliant structure

## Resources

* Linux `read()` manual
* Static variables in C
* 42 get_next_line subject
* File descriptors in Unix systems

### AI Usage

AI was used for:

* Concept explanation
* Algorithm structuring
* Documentation writing

AI was **not used** to generate core project logic blindly — the implementation logic and debugging were done manually.
