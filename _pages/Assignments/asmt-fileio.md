---
layout: assignment
permalink: Assignments/FileIO
title: "CS376: Operating Systems - File I/O"

info:
  coursenum: CS376
  purpose: "Read a file with system calls, search it for a word, and write the matching lines to a new file. You practice file descriptors, buffers and command-line arguments."
  points: 100
  goals:
    - Create and modify files using the C standard I/O interface

  first_draft:
    description: "A short first draft, scored 1 to 3 in each category. Submit it by its due date and use the feedback in your final draft."
    rubric:
      - description: "Plan"
        one: "No plan yet."
        two: 'A plan with gaps: some steps, but not how you will test them.'
        three: 'A clear plan: the steps, the data you need, and how you will check it works.'
      - description: "Read the file"
        one: "No code reads the input file yet."
        two: "The file is opened and read, but only for a simple case or without the size from fstat."
        three: "The file is opened, sized with fstat and read into a malloc'ed buffer, and you can show its contents."
      - description: "Search and print"
        one: "No searching yet."
        two: "Tokenizing or matching is started, but it does not yet print the right lines."
        three: "Lines are tokenized and a matching line prints for a simple search word."
      - description: "Questions for feedback"
        one: "No questions or notes."
        two: "A question or a blocker is described, but not what you tried."
        three: "Specific questions about what is hard, with what you already tried."
      - description: "Submitted on time"
        one: "Submitted two or more days late, or not at all."
        two: "Submitted up to one day late."
        three: "Submitted on or before the due date and time."
      - description: "Documentation and naming"
        one: "No comments or notes explaining the draft, and names are cryptic (for example a.out, test1, x1)."
        two: 'Some comments or notes, but they restate the code or skip how to run it, or several names are unclear. Expected: comments on what works and what does not yet, and argv[1] and argv[2] as the page names them.'
        three: 'Comments or notes explain what exists, what is missing, and how to run it, and names follow the assignment where it specifies them and are descriptive and consistent elsewhere. Expected: comments on what works and what does not yet, and argv[1] and argv[2] as the page names them.'
      - description: "Files and organization"
        one: "Files are missing or dumped together with build output or old copies."
        two: 'The main files are present, with a few stray or misplaced items. Expected: your .c file, Makefile and a sample input.'
        three: 'Only the files needed for the draft are included, in a clear layout. Expected: your .c file, Makefile and a sample input.'
  rubric:
    - weight: 8
      description: 'Open the input file and size the buffer: open, fstat, malloc size+1, null terminator'
      preemerging: "The input file is not opened with open, or the program crashes before reading."
      beginning: "The file is read, but the size is hard-coded or the buffer is a fixed array."
      progressing: "The file is opened and the buffer is allocated, but the size is off by one or the terminator is missing."
      proficient: "argv[1] is opened with open, fstat gives the size, a buffer of size plus 1 is malloc'ed, and the last byte is set to the null terminator."
    - weight: 6
      description: "Read the contents with read (or rio_readn) into the buffer"
      preemerging: "File contents are never read into the buffer."
      beginning: "Only part of the file is read, or fread or fgets is used instead of the required system calls."
      progressing: "The file is read fully in normal cases, but a short read or an error return is not handled."
      proficient: "The whole file is read into the buffer with read or rio_readn, short reads are handled, and the return value is checked."
    - weight: 8
      description: 'Command-line arguments and the search prompt: argc check, argv names, fgets'
      preemerging: "File names are hard-coded and the program does not use argv or fgets."
      beginning: "The file names are read from argv, but without checking argc, or the search word is hard-coded."
      progressing: "The arguments are used correctly, but the argc check or the error exit code is missing."
      proficient: "argc is checked before argv is used, a usage error is printed and the program exits nonzero when it is too small, argv[1] and argv[2] are the read and write files, and fgets reads the search word."
    - weight: 10
      description: "Tokenize by newline, then by space"
      preemerging: "No tokenizing is done, or the code reads past the ends of the arrays."
      beginning: "Only lines, or only words, are tokenized, so matching works for some inputs."
      progressing: "Lines and words are split correctly in normal cases, but a blank line or trailing space causes a wrong or crashing result."
      proficient: "The buffer is split into lines with strtok (or the tokenize helper), each line is split into words, and the count parameter is used to bound both loops."
    - weight: 10
      description: "Match words with strcmp and print each matching line once"
      preemerging: "No matching lines are found or printed."
      beginning: "Matching works for some cases, but prints non-matching lines or misses matches."
      progressing: "Matching lines print, but a line with the word twice prints twice, or case or trailing newline causes a missed match."
      proficient: "A line is printed exactly once when any word equals the search word (using strcmp), and lines with no match are skipped."
    - weight: 8
      description: 'Write matches to the output file: O_CREAT, O_RDWR, 0666'
      preemerging: "No output file is created."
      beginning: "The output file is created but left empty or written only sometimes."
      progressing: "The file is created and written, but with wrong flags or permissions, or a line is missing or mangled."
      proficient: "argv[2] is created with O_CREAT and O_RDWR and permissions 0666, and the matching lines are written to it, and the file holds exactly what the screen printed."
    - weight: 6
      description: 'Cleanup and error handling: close, free, return codes'
      preemerging: "Nothing is freed or closed, and failures crash the program."
      beginning: "Some memory is freed, or system calls are unchecked."
      progressing: "Memory is freed and files are closed, but one leak or unchecked failure remains."
      proficient: "Every file is closed, every malloc'ed buffer and token array is freed, system call failures print a message, and valgrind shows no leaks."
    - weight: 6
      description: 'Makefile: make, make run, make test, make clean'
      preemerging: "No Makefile is submitted."
      beginning: "One or two targets work; the others are missing or fail."
      progressing: "Three of the four targets work as described."
      proficient: "All four targets work as the Makefile Requirements table says, including csapp.c when used, and make test prints pass/fail output for a known word."
    - weight: 5
      description: "Submitted on time"
      preemerging: "Not submitted before it closes, 10 days after the due date."
      beginning: "Submitted two or more days late, before it closes. The 10% per day late penalty also applies."
      progressing: "Submitted up to one day late. The 10% late penalty also applies."
      proficient: "Submitted on or before the due date and time."
    - weight: 4
      description: "Submission logistics"
      preemerging: "Nothing usable reaches Canvas, or the submission cannot be opened."
      beginning: 'Several directions are not followed: for example the wrong file type, work split across repeated or separate submissions, or a source file, the Makefile or the README missing from the submission.'
      progressing: "One submission in the right place, with one small slip, such as a file that needs renaming or a link that does not open."
      proficient: "One Canvas submission in the format the assignment asks for (a zip with your .c file(s), csapp.c and csapp.h if used, the Makefile, the README and a sample input file); every file and link opens on the first try."
    - weight: 6
      description: "Documentation"
      preemerging: "No README, and almost no comments in the code."
      beginning: "The documentation is thin: it restates the code or leaves out how to build and run it."
      progressing: "The documentation covers the main parts and how to build and run, with one gap or unclear passage."
      proficient: "Complete and clear: a README that says how to build, run and test the program and what each argument does, plus comments at the non-trivial points of the code. It explains what each part does and why."
    - weight: 4
      description: "All required files included"
      preemerging: "Half or more of the required items are missing or will not open."
      beginning: "One or two required items are missing or will not open."
      progressing: "Every required item is present, but one is incomplete, for example an empty section or an unfinished file."
      proficient: 'Every required item is present, complete and opens: the .c source (and csapp.c and csapp.h if used), Makefile, README, and a sample input file.'
    - weight: 3
      description: "Nothing extraneous"
      preemerging: 'The real files are buried in clutter: build output, compiled binaries, virtual environments, large data or old copies.'
      beginning: "Several unneeded items are included, such as object files, core dumps, editor or OS files (.DS_Store, *.swp) or duplicate copies."
      progressing: "One or two stray items are included, for example one compiled binary or a backup file."
      proficient: 'Only the required files are included: no build output, compiled files, core dumps, editor or OS files, duplicate or old copies, large data files, or secrets.'
    - weight: 3
      description: "Organization"
      preemerging: "Files are dumped without structure, or one file mixes unrelated work so a reader cannot find anything."
      beginning: 'A structure exists but is inconsistent: the code is hard to follow, or indentation and formatting change from file to file.'
      progressing: "The layout is clear, with one inconsistency in order, indentation or file placement."
      proficient: "One clear source layout (main, tokenize and helper functions in a sensible order) with the Makefile and README at the top of the submission; order, indentation and formatting are consistent, and a reader finds each part without asking."
    - weight: 3
      description: "Naming"
      preemerging: "Names the assignment specifies are ignored, and other names are cryptic or misleading (for example a.out, test1, x1, final2)."
      beginning: "Several names the assignment specifies are not used (argv[1] is the file to read and argv[2] the file to write, helper names such as tokenize, and descriptive variable names), or many other names are unclear, and some are cryptic single letters."
      progressing: "The names the assignment specifies are used, and other names are descriptive, with a few exceptions or one inconsistency."
      proficient: "The names the assignment specifies are used exactly (argv[1] is the file to read and argv[2] the file to write, helper names such as tokenize, and descriptive variable names); every other name is descriptive and follows one reasonable convention of your choosing, applied consistently, and any commits have meaningful messages."
    - weight: 10
      description: "Use of first-draft feedback"
      preemerging: "No sign that the first-draft feedback was read, and the revision does not mention it."
      beginning: "The feedback is mentioned, but the revision changes little."
      progressing: "The revision changes things in response to the feedback, and a short note says what changed and why."
      proficient: "The revision responds to the feedback throughout, and a short reflection says what changed, what did not, and why."
  readings:
    - rlink: https://csapp.cs.cmu.edu/3e/ics3/code/include/csapp.h
      rtitle: "csapp.h"
    - rlink: https://csapp.cs.cmu.edu/3e/ics3/code/src/csapp.c
      rtitle: "csapp.c"
    - rlink: https://condor.depaul.edu/glancast/374class/docs/csapp_compile_guide.html
      rtitle: "Compiling with the CSAPP Library"
    - rlink: "https://makefiletutorial.com/"
      rtitle: "Makefile Tutorial"
    - rlink: "https://www.cs.colby.edu/maxwell/courses/tutorials/maketutor/"
      rtitle: "A Simple Makefile Tutorial"
    - rlink: ../KernelDataStructures#part-3-reading-file-data-structures
      rtitle: "How the Kernel Represents Open Files (fd table, struct file, inode, dentry)"

tags:
  - files

---

> **Core Concepts.** Every `open`, `read` and `close` you write sets off a chain of kernel data structures. To see what happens behind those calls, read [Part 3 of the Kernel Data Structures reference](../KernelDataStructures#part-3-reading-file-data-structures). It explains why a file descriptor is "just an int" and where the file offset lives.

## What to Do

You write one C program. It reads the file named in `argv[1]`, asks you for a word, and writes every line that contains the word to the file named in `argv[2]`. Work alone. Plan on four to six hours.

Check `argc` first. If it is less than 3, print an error and `exit` or `return` a nonzero value. Recall that `argv[0]` is the program name.

1. `open` the file in `argv[1]`. Use `fstat` to get its size. `malloc` a buffer of that size plus 1, and set the last byte to `\0`.
2. `read` that many bytes from the file into the buffer.
3. Ask for the search word with `fgets(buf, 1024, stdin);`. Allocate `buf` with at least 1025 bytes so there is room for the terminator. `fgets` keeps the newline, so trim it before you compare.
4. Split the buffer into lines with the `tokenize` function below, using `"\n"` as the delimiter. It returns a `char**` and sets `count` to the number of lines.
5. For each line, tokenize it again by spaces. For each word, use `strcmp` to compare it to the search word. On a match, keep the line and stop checking the rest of its words, so a line is never kept twice.
6. Create the output file with `O_CREAT` and `O_RDWR` and permissions `0666`. Write each matching line to it. Skip the lines that do not match.
7. `close` both files and `free` everything you allocated.

Start with steps 1 and 2 and print the buffer. Add one step at a time.

Before you write these helpers, follow a complete, smaller example in the [File I/O Walkthrough](../Tutorials/FileIOWalkthrough): it opens a file, sizes it with `fstat`, reads it in a loop, prints and counts the records, and writes a report.

## Helpful Utility Functions

### Tokenizing a String

`tokenize` uses `strtok` to split a string. It takes the input, a string of delimiters, and a pointer to a count that it fills in.

<!-- run: id=cs376-asmt-fileio-1 viz=c -->
```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char** tokenize(char* input, const char* delimiter, int* tokenCount) {
    char** tokens = NULL;
    int capacity = 10; // Initial capacity for the array of tokens
    *tokenCount = 0; // Initialize the token count

    // Allocate initial memory for tokens
    tokens = (char**)malloc(capacity * sizeof(char*));
    if (tokens == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return NULL;
    }

    // Duplicate the input string to avoid modifying the original string
    char* inputDup = strdup(input);
    if (inputDup == NULL) {
        free(tokens);
        fprintf(stderr, "Memory allocation failed\n");
        return NULL;
    }

    // Tokenize the input string
    char* token = strtok(inputDup, delimiter);
    while (token != NULL) {
        if (*tokenCount >= capacity) {
            // Increase capacity
            capacity *= 2;
            char** temp = (char**)realloc(tokens, capacity * sizeof(char*));
            if (temp == NULL) {
                // Cleanup and error handling
                for (int i = 0; i < *tokenCount; ++i) {
                    free(tokens[i]);
                }
                free(tokens);
                free(inputDup);
                fprintf(stderr, "Memory allocation failed\n");
                return NULL;
            }
            tokens = temp;
        }

        // Duplicate token and add to the array
        tokens[*tokenCount] = strdup(token);
        if (tokens[*tokenCount] == NULL) {
            // Cleanup and error handling
            for (int i = 0; i < *tokenCount; ++i) {
                free(tokens[i]);
            }
            free(tokens);
            free(inputDup);
            fprintf(stderr, "Memory allocation failed\n");
            return NULL;
        }

        (*tokenCount)++;
        token = strtok(NULL, delimiter);
    }

    free(inputDup); // Cleanup the duplicated string
    return tokens;
}

int main() {
    char input[] = "This is a test string, with several delimiters.";
    const char* delimiter = " ,."; // Tokenize based on space, comma, and period
    int tokenCount = 0;

    char** tokens = tokenize(input, delimiter, &tokenCount);
    if (tokens != NULL) {
        for (int i = 0; i < tokenCount; i++) {
            printf("%d: %s\n", i + 1, tokens[i]);
            free(tokens[i]); // Free each token
        }
        free(tokens); // Free the array of tokens
    }

    return 0;
}
```
[Visualize this example](https://billjr99.github.io/Ursinus-CS376/viz/#cs376-asmt-fileio-1) <!-- code-viz link -->

### Comparing Two Strings

`strcmp` returns `0` when two strings are equal:

<!-- run: id=cs376-asmt-fileio-2 viz=c -->
```c
#include <stdio.h>
#include <string.h>

int main() {
    // Define pairs of strings to compare
    char* pairs[][2] = {
        {"apple", "apple"}, // Equal strings
        {"apple", "banana"}, // Lexicographically less
        {"banana", "apple"}, // Lexicographically greater
        {"apple", "Apple"}, // Case sensitivity, 'a' > 'A' in ASCII
        {"", ""}, // Both strings are empty
        {"apple", ""}, // Non-empty string compared with an empty string
        {"apple", "apple"} // The strings are equal
    };

    // Calculate the number of pairs
    int numPairs = sizeof(pairs) / sizeof(pairs[0]);

    for (int i = 0; i < numPairs; i++) {
        // Compare the strings
        int result = strcmp(pairs[i][0], pairs[i][1]);

        // Print the result of the comparison
        printf("Comparing \"%s\" and \"%s\": ", pairs[i][0], pairs[i][1]);
        if (result < 0) {
            printf("The first string is less than the second string.\n");
        } else if (result > 0) {
            printf("The first string is greater than the second string.\n");
        } else {
            printf("The strings are equal; result == 0.\n");
        }
    }

    return 0;
}
```
[Visualize this example](https://billjr99.github.io/Ursinus-CS376/viz/#cs376-asmt-fileio-2) <!-- code-viz link -->

### Trimming Whitespace from a String

Tokenizing can leave a newline or a stray space at the end of a string. This loop cuts the string at the first blank character:

```c
#include <ctype.h>
#include <string.h>

void trim(char* s) {
  for(int i = 0; i < strlen(s); i++) { 
      if(isspace(s[i])) { // this is equivalent to checking if s[i] == ' ' || s[i] == '\n' ... (and other blank characters)
          s[i] = '\0';
       }
  }
}
```

## Using the CSAPP Reliable I/O Functions

A `read` or `write` can transfer fewer bytes than you asked for. This is called a short count. For example, asking `read` for 512 bytes when only 100 remain in the file returns 100. The `rio_readn` and `rio_writen` functions in `csapp.c` and `csapp.h` (from the CS:APP textbook) repeat the call until all `n` bytes are done, or `rio_readn` reaches end of file. Using them is optional.

### Using `rio_readn`

`csapp.h` is not in this repository. Download [`csapp.h`](https://csapp.cs.cmu.edu/3e/ics3/code/include/csapp.h) and [`csapp.c`](https://csapp.cs.cmu.edu/3e/ics3/code/src/csapp.c) from the CS:APP site and save them beside the program, then compile with `gcc -pthread -o myprogram myprogram.c csapp.c`.

```c
#include "csapp.h"

int main() {
    int fd = open("myfile.txt", O_RDONLY);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    ssize_t n;
    char buf[1024];
    n = rio_readn(fd, buf, sizeof(buf));
    if (n < 0) {
        perror("read");
        return 1;
    }

    printf("Read %zd bytes\n", n);
    close(fd);
    return 0;
}
```

The `rio_writen` program uses the same `csapp.h` and `csapp.c`, with the same compile line.

### Using `rio_writen`

```c
#include "csapp.h"

int main() {
    int fd = open("myfile.txt", O_WRONLY | O_CREAT, S_IRUSR | S_IWUSR);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    const char* buf = "Hello, world!";
    ssize_t n = rio_writen(fd, (void *)buf, strlen(buf));
    if (n != strlen(buf)) {
        perror("write");
        return 1;
    }

    printf("Wrote %zd bytes\n", n);
    close(fd);
    return 0;
}
```

### Compiling the Program

Save `csapp.c` and `csapp.h` in your project folder. Then, if your program is `myprogram.c`, compile with:

```
gcc -lpthread -o myprogram myprogram.c csapp.c
```

On some systems the flag is `-pthread` instead of `-lpthread`.

## Makefile

Include a `Makefile` that builds and tests your program. A shell script of test cases that the Makefile calls is fine.

| Target | What it does |
| --- | --- |
| `make` | Compiles your program (with `csapp.c` if used) with no errors. |
| `make run` | Builds if needed and runs on a sample input and output file. |
| `make test` | Builds if needed and runs your tests, such as searching a known word in a sample file, printing pass or fail. |
| `make clean` | Removes executables, object files, generated output files and core dumps. |

## What to Turn In

Make one Canvas submission. You work on your own.

1. One zip file with these at the top level:
   - Your `.c` files.
   - `csapp.c` and `csapp.h`, if you used them.
   - `Makefile` with the targets above.
   - `README` that says how to build and run and what output to expect.
   - A sample input file that `make run` and `make test` use.
2. Use the exact names this page gives. Name everything else clearly and the same way throughout.
3. Leave out compiled files, core dumps, editor and OS files (`.DS_Store`, `*.swp`), old copies and large data files. If you submit a GitHub repository, add a `.gitignore` for them.

## How It Is Graded

The rubric at the bottom of this page has one row for each step above, then rows for turning it in on time, documenting it, including every file, leaving out extras, organization and naming. Read the Proficient column before you submit.

## Self-Check

- `make` compiles with no warnings you cannot explain, and `make clean` leaves only your source files.
- Run it with fewer than two file names. It should print an error and exit.
- Search for a word that appears in two lines and a word that appears in none. The output file should hold exactly the matching lines.
- Run `valgrind ./myprogram` on a sample. It should report no leaks and no invalid reads.

