---
layout: assignment
permalink: Assignments/FileIO
title: "CS376: Operating Systems - File I/O"

info:
  coursenum: CS376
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
        one: "Submitted after the first-draft due date, or not at all."
        two: "Submitted within one day after the first-draft due date."
        three: "Submitted on or before the first-draft due date and time."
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
      preemerging: "Submitted after the deliverable closed (more than 10 days late, or in finals week), or never submitted."
      beginning: "Submitted 4 to 10 days after the due date, so the late penalty of 10% per day is 40% or more."
      progressing: "Submitted 1 to 3 days after the due date, so a late penalty of 10% to 30% applies."
      proficient: "Submitted on or before the due date and time, with no late penalty."
    - weight: 4
      description: "Submission logistics"
      preemerging: "Nothing usable reaches Canvas, or the submission cannot be opened."
      beginning: 'Several directions are not followed: for example the wrong file type, work split across repeated or separate submissions, or a source file, the Makefile or the README missing from the submission.'
      progressing: "One submission in the right place, with one small slip, such as a file that needs renaming or a link that does not open."
      proficient: "One Canvas submission in the format the assignment asks for (a zip with your .c file(s), csapp.c and csapp.h if used, the Makefile, the README and a sample input file); every file and link opens on the first try."
    - weight: 6
      description: "Documentation"
      preemerging: "No README, and the code has almost no comments."
      beginning: 'The documentation is present but thin: it restates the code or leaves out how to build and run it (expected: a README that says how to build, run and test the program and what each argument does, plus comments at the non-trivial points of the code).'
      progressing: 'Documentation covers the main parts and how to build and run, with one gap or unclear passage (expected: a README that says how to build, run and test the program and what each argument does, plus comments at the non-trivial points of the code).'
      proficient: 'Complete and clear: a README that says how to build, run and test the program and what each argument does, plus comments at the non-trivial points of the code. It says what each part does and why, how to build and run, and what output to expect.'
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

> **Core Concepts - why this matters.** This assignment reinforces the essential OS topic of *the file abstraction and system-level I/O*. Every `open`, `read`, and `close` you write here trips a chain of kernel data structures - the per-process file-descriptor table, `struct file`, `dentry`, and `inode`. To see what happens on the kernel side of the calls you are making, read [Part 3 of the Kernel Data Structures reference](../KernelDataStructures#part-3-reading-file-data-structures); it explains why a file descriptor is "just an int" and where the file offset actually lives.

In this assignment, you will open a text file, get its size, `malloc` a buffer, and read the contents of the file into that buffer.  

To read a string from the console, you can use the line `fgets(buf, 1024, stdin);` from `stdio.h`, assuming that `buf` is `malloc`'ed to at least `1025` bytes (I am leaving room for a null terminator in case you wish to print the buffer!).  Using this, prompt the user to enter a word to search the text file for.  

Loop over each line of the file contents by tokenizing it by the newline `\n` character.  For each line, tokenize that line by spaces.  Then, loop over this list of tokens and check if the token matches that line.  If it does, print the entire line to the screen.

Lastly, create a new file using `O_CREAT` and write these matching lines to the new text file (so that lines that do not match are skipped).  Be sure to open the file with `0666` permissions and with `O_RDWR` so that you can both read and write to the file.  

The filename should be given via `argv` command line parameters.  The filename to read will be in `argv[1]` and the filename to write will be in `argv[2]` (recall that the program name is `argv[0]`).  Be careful to check `argc` before accessing these values.  If `argc` is not at least 3, print an error message to the screen and `exit` or `return` a nonzero token value to indicate that an error has occurred.

`close` the file and `free` any memory when done.

## What to Do

1. Begin by `open`ing the file given by `argv[1]`.  Use `fstat` to get the size of the file, and `malloc` a buffer equal to that size plus `1`.  This buffer will hold the contents of your file.  Set the last index of this buffer to `\0` for the null terminator.

2. Now, `read` this file contents into your buffer.  You'll read a number of bytes equal to the size of the file, from the file descriptor you got when you called `open`, and into the buffer you just created.

3. Next, tokenize the buffer by newline.  This will return a `char**` that represents an array of lines of text in your file.  A tokenize function that uses `strtok` is given below.

4. Now, loop over that array.  My `tokenize` function accepts a `count` paramter by reference that will contain the size of the array, so you know how far to loop!  You want to check if your `argv[2]` search string is in this line, so you will want to tokenize each line by space.  Do that now, and created a nested loop that iterates over the words that you get back.  

5. Using `strcmp`, check if each word matches your search string.  If it does, print the line, and break out of this inner loop (since you don't need to print it twice).  

6. Finally, instead of printing to the screen, modify this program to open another file, and write the matching lines to the file.

## Helpful Utility Functions

### Tokenizing a String

You can use the `strtok` function to tokenize a string.  Here is a function that dynamically allocates (and re-allocates) an array of tokens given an input string, a string of possible delimiters, and an integer representing the number of tokens found (passed as a pointer so that updates are seen in the `main` function).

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

You can compare two strings using the `strcmp` function, which returns `0` when the strings are equal.  Here is an example:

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

Sometimes, tokenizing a string will leave the newline character or a stray space at the end of your string.  You can remove these using a loop over the array:

```c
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

To deal with short counts, you can use the built-in loops of `rio_readn` and `rio_writen` in the `csapp.c` and `csapp.h` file.  The `rio_readn` and `rio_writen` functions are part of the Robust I/O (RIO) package provided by the "Computer Systems: A Programmer's Perspective" (CS:APP) textbook. These functions are designed to handle the complexities and potential partial read/write issues associated with Unix I/O operations known as **short counts**. They provide a more reliable way to perform reading and writing operations on files, network sockets, and other I/O channels.  They are designed to mirror the standard `read` and `write` functions, and work as follows:

- `rio_readn`: This function attempts to read n bytes from a file descriptor into a user buffer. It deals with the partial read problem by continuing to read until all n bytes have been read or an end-of-file (EOF) is reached.
- `rio_writen`: Conversely, this function writes n bytes from a user buffer to a file descriptor. It addresses the partial write issue by continuing to write until all n bytes have been written.

### Using `rio_readn`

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

Save the `csapp.c` and `csapp.h` files into your project directory and compile them with the following command (assuming your program is called `myprogram.c` and consists of only that single file otherwise):

```
gcc -lpthread -o myprogram myprogram.c csapp.c
```

On some systems, the correct parameter is `-pthread` instead of `-lpthread`.

## Makefile

Be sure to include a Makefile with your submission that builds and tests your program.  If you prefer, you can include a shell script of test cases that you execute via the Makefile.

### Makefile Requirements

Your submission must include a `Makefile` supporting the following standard targets:

| Target       | What it must do                                                                     |
| ------------ | ----------------------------------------------------------------------------------- |
| `make`       | Compile your program (with `csapp.c` if used) with no errors.                        |
| `make run`   | Build if needed and run your program against a sample input and output file.          |
| `make test`  | Build if needed and run your test cases (e.g., search for a known word in a sample file), printing observable pass/fail output. |
| `make clean` | Remove all executables, object files, generated output files, and core dumps.        |

## What to Turn In

Make one Canvas submission for this assignment. You work on your own unless the page says otherwise.

1. A single zip file (name it clearly), with the files below at one level (no extra enclosing folders):
   - Your `.c` source file or files
   - `csapp.c` and `csapp.h`, if you used them
   - `Makefile` with the targets in the Makefile Requirements table above
   - `README` that says how to build and run and what output to expect
   - A sample input file that your `make run` and `make test` use
2. Where this page names a file, use that exact name. Otherwise name files clearly and use the same convention throughout.
3. Leave out build output and compiled files (object files, executables, core dumps), editor and OS files such as `.DS_Store` and `*.swp`, old copies, and large data files. If you submit a GitHub repository instead of a zip, add a `.gitignore` for these files.
