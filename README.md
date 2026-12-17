*This project has been created as part of the 42 curriculum by hamkaddo

# get_next_line

## Description

**get_next_line** is a project from the 42 curriculum that introduces file reading and static variables in C.

The goal of this project is to write a function called `get_next_line()` that reads a file descriptor and returns one line at a time.

A line is defined as a sequence of characters ending with a newline character (`\n`), or the remaining content when the end of the file is reached.

The function must work with different buffer sizes and handle files of different lengths without losing or duplicating data.

### Main objectives

- Understand how the `read()` function works.
- Learn how to manage static variables.
- Handle dynamic memory allocation.
- Manipulate strings efficiently.
- Manage file descriptors.
- Handle end-of-file and reading errors.
- Avoid memory leaks and invalid memory access.

### Bonus part

The bonus part extends the mandatory implementation with the following features:

- Use only one static variable.
- Handle multiple file descriptors simultaneously.
- Maintain separate reading states for each file descriptor.
- Allow switching between file descriptors without losing previously stored data.

The bonus implementation uses an array of pointers to store the remaining content for each file descriptor.

## Instructions

### Compilation

The project does not require an external library.

Compile the mandatory part using:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line.c get_next_line_utils.c main.c -o gnl
```

Compile the bonus part using:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 \
get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl
```

You can change `BUFFER_SIZE` during compilation to test different buffer sizes.

For example:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 \
get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl
```

### Execution

Run the compiled program:

```bash
./gnl
```

The `main.c` file is only an example or test file and is not part of the required submission.

### Function prototype

```c
char *get_next_line(int fd);
```

The function returns:
- A line read from the file descriptor, including `\n` if present.
- The remaining content if EOF is reached without a final newline.
- `NULL` when there is nothing left to read or when an error occurs.

### Project files

Mandatory files:

```text
get_next_line.c
get_next_line.h
get_next_line_utils.c
```

Bonus files:

```text
get_next_line_bonus.c
get_next_line_bonus.h
get_next_line_utils_bonus.c
```

## Algorithm Explanation

The algorithm is based on reading data in chunks and storing unread characters between function calls.

### 1. Reading data

The `read()` function reads up to `BUFFER_SIZE` characters from the given file descriptor.

The data is stored in a temporary buffer and added to the previously saved content.

Reading continues until:
- A newline character is found.
- The end of the file is reached.
- A reading error occurs.

### 2. Storing remaining content

A static variable is used to preserve characters that have been read but do not belong to the current line.

For example, if the buffer contains:

```text
Hello\nWorld\n
```

The first call returns:

```text
Hello\n
```

The remaining content:

```text
World\n
```

is stored for the next call.

This avoids losing characters between function calls.

### 3. Extracting a line

Once a newline is found or EOF is reached, the algorithm extracts the first complete line from the stored content.

The returned string includes the newline character when one exists.

### 4. Updating the remaining content

After extracting a line, the algorithm removes the returned portion from the stored content.

Only the characters that have not yet been returned are preserved for the next call.

### 5. Memory management

Dynamic memory allocation is used to store and manipulate strings of different sizes.

Allocated memory is freed when it is no longer needed.

The implementation must handle allocation failures and reading errors carefully to avoid memory leaks.

## Bonus Algorithm: Multiple File Descriptors

The bonus implementation uses one static array:

```c
static char *left_over[OPEN_MAX];
```

Each index represents a file descriptor and stores its corresponding remaining content.

For example:

- `left_over[3]` stores the remaining content of FD 3.
- `left_over[4]` stores the remaining content of FD 4.
- `left_over[5]` stores the remaining content of FD 5.

This allows the function to switch between different file descriptors while preserving their individual reading states.

Each file descriptor can be read independently without mixing the contents of different files.

## Testing

The project should be tested with different file contents and buffer sizes.

Important test cases include:

- Empty files.
- Files containing one line.
- Files containing multiple lines.
- Files without a final newline.
- Files containing only newline characters.
- Very long lines.
- Different `BUFFER_SIZE` values.
- Invalid file descriptors.
- Closed file descriptors.
- Multiple file descriptors read alternately.
- Reading from standard input.

Memory management can be checked using Valgrind:

```bash
valgrind --leak-check=full --show-leak-kinds=all ./gnl
```

## Resources

The following resources were useful for understanding the concepts used in this project:

- `read()` documentation: https://man7.org/linux/man-pages/man2/read.2.html
- `malloc()` documentation: https://man7.org/linux/man-pages/man3/malloc.3.html
- `free()` documentation: https://man7.org/linux/man-pages/man3/free.3.html
- Static variables in C: https://en.cppreference.com/w/c/language/static.html
- File descriptors: https://man7.org/linux/man-pages/man2/open.2.html
- Valgrind documentation: https://valgrind.org/docs/manual/manual.html

### AI Usage

AI tools were used as learning and assistance resources during the development of this project.

They helped with:
- Understanding the `get_next_line` requirements.
- Explaining the reading algorithm and static variable behavior.
- Identifying potential bugs in the implementation.
- Understanding memory management and edge cases.
- Reviewing test results and suggesting debugging approaches.
- Improving the project documentation.

The implementation, testing, debugging, and final understanding of the code remain the responsibility of the student. AI-generated suggestions were reviewed and tested as part of the learning process.

## Conclusion

The get_next_line project provides practical experience with file descriptors, static variables, dynamic memory allocation, and string manipulation in C.

The bonus part adds the challenge of managing multiple file descriptors simultaneously while preserving their individual reading states.