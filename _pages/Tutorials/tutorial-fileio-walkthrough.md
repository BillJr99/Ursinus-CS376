---
layout: default-standard
permalink: /Tutorials/FileIOWalkthrough
title: "CS376: Operating Systems - File I/O Walkthrough"
tags:
  - file io
  - tutorial
---

<h1 style="position:absolute;width:1px;height:1px;margin:-1px;padding:0;overflow:hidden;clip:rect(0 0 0 0);white-space:nowrap;border:0">{{ page.title }}</h1>

> **Core Concepts.** This walkthrough uses the four calls behind every file operation
> in the course: `open`, `read`, `write` and `close`, plus `fstat` to size the file.
> It builds one small program from empty buffer to a finished report, so you can see
> the order of the calls and the error checks between them. It is a worked example,
> not a solution to the [File I/O assignment](../Assignments/FileIO): that assignment
> searches a file for a word and copies the matching lines, and this program does
> neither.

## What You Build

`filewalk.c` reads a text file of one record per line, prints every non-empty line
numbered, reports how many records it saw and which line was longest, and writes
those two numbers to a second file. The data is `names.txt`:

```text
Ada Lovelace 1815
Grace Hopper 1906
Alan Turing 1912
Katherine Johnson 1918
Dennis Ritchie 1941
```

Both files are in [`files/tutorials/fileio/`](https://github.com/BillJr99/Ursinus-CS376/tree/gh-pages/files/tutorials/fileio).
The program is 106 lines because every call checks its return value; each check
is the point.

## Step 1: Open the Input and Ask How Big It Is

`open` returns a file descriptor, a small integer, or `-1` on error. `O_RDONLY`
asks for read-only access:

```c
int in = open(argv[1], O_RDONLY);
if (in < 0) {
    perror("open input");
    return 1;
}
```

`fstat` fills a `struct stat` for an already-open descriptor. `st.st_size` is the
file's size in bytes, which is the number of bytes we will ask `read` for:

```c
struct stat st;
if (fstat(in, &st) < 0) {
    perror("fstat");
    close(in);
    return 1;
}
```

Notice the cleanup: when `fstat` fails, the function closes the descriptor it opened
before returning. Every successful `open` needs exactly one `close`.

## Step 2: Allocate the Buffer

The file is small, so one buffer of `st.st_size + 1` bytes holds it. The extra byte is
for the `\0` terminator that lets us print parts of the buffer as strings:

```c
char *buf = malloc((size_t)st.st_size + 1);
if (buf == NULL) {
    perror("malloc");
    close(in);
    return 1;
}
```

## Step 3: Read the Whole File, in a Loop

`read` takes the descriptor, the address to fill and the most bytes it may read. It
returns the number of bytes it actually read. A single `read` may return fewer bytes
than asked for, which is called a **short count**, so loop until the buffer is full:

```c
size_t got = 0;
while (got < (size_t)st.st_size) {
    ssize_t n = read(in, buf + got, (size_t)st.st_size - got);
    if (n < 0) {
        if (errno == EINTR) {
            continue;              /* interrupted, try again */
        }
        perror("read");
        free(buf);
        close(in);
        return 1;
    }
    if (n == 0) {
        break;                     /* end of file before st_size */
    }
    got += (size_t)n;
}
buf[got] = '\0';
close(in);
```

Three things to notice. The second argument is `buf + got`, so each chunk lands where
the last one ended. The count is `st.st_size - got`, so we never ask for more than the
space left. And a signal can interrupt `read`; `EINTR` means try the same call again,
not give up.

## Step 4: Walk the Buffer Once

The file is now an ordinary string in memory. One pass prints each line with its
record number, counts the records and measures the longest line:

```c
size_t records = 0, longest = 0, len = 0;
for (size_t i = 0; i <= got; i++) {
    if (i == got || buf[i] == '\n') {
        if (len > 0) {
            printf("%3zu | %.*s\n", ++records, (int)len, buf + i - len);
            if (len > longest) {
                longest = len;
            }
        }
        len = 0;
    } else {
        len++;
    }
}
printf("records: %zu, longest line: %zu characters\n", records, longest);
```

`%.*s` prints a string that is not null-terminated by giving `printf` the length:
it prints exactly `len` characters starting at `buf + i - len`.

## Step 5: Write the Report

`open` with `O_WRONLY | O_CREAT | O_TRUNC` opens the report for writing, creates it
if it is missing, and empties it if it already exists. The final argument, `0644`,
is the permission bits used only when the file is created (`rw-r--r--`). Then write
once and close:

```c
int out = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
if (out < 0) {
    perror("open output");
    free(buf);
    return 1;
}
char report[128];
int m = snprintf(report, sizeof report, "records=%zu\nlongest=%zu\n", records, longest);
if (write(out, report, (size_t)m) != m) {
    perror("write");
    close(out);
    free(buf);
    return 1;
}
if (close(out) < 0) {
    perror("close output");
    free(buf);
    return 1;
}

free(buf);
return 0;
```

`snprintf` is used here instead of `sprintf` because it takes the buffer size and
cannot overflow the 128-byte array.

## Compile and Run

From `files/tutorials/fileio/`:

```
gcc -Wall -Wextra -o filewalk filewalk.c
./filewalk names.txt report.txt
```

Compiled with `gcc -Wall -Wextra` and run on the five records above, it prints:

```text
  1 | Ada Lovelace 1815
  2 | Grace Hopper 1906
  3 | Alan Turing 1912
  4 | Katherine Johnson 1918
  5 | Dennis Ritchie 1941
records: 5, longest line: 22 characters
```

and writes `report.txt`:

```text
records=5
longest=22
```

## What This Leaves Out

This example deliberately skips three things the File I/O assignment asks you to do:
it does not tokenize lines with `strtok`, it does not compare words with `strcmp`,
and it does not copy selected lines to another file. Those steps are in
[the assignment](../Assignments/FileIO), starting from its own utility functions.
