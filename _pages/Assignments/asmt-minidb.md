---
layout: assignment
permalink: Assignments/MiniDB
title: "CS376: Operating Systems - Mini Database"

info:
  coursenum: CS376
  purpose: "Build a small database in C that stores tables in a file and answers SQL-like commands. A database is structured bytes on disk plus code that reads and writes them."
  points: 100
  goals:
    - Synthesize a functional mini-database program in C, demonstrating creativity in choosing and implementing a file format (e.g., flat file, XML, JSON, CSV, binary, or custom format).
    - Analyze standard library file operations (or CSAPP file I/O libraries) and apply these concepts effectively to handle data storage and retrieval.
    - Develop a mechanism that allows the selection of a database through a command-line parameter, incorporating the functionality to create a new database if it does not exist.
    - Create and modify files using the C standard I/O interface

  rubric:
    - weight: 8
      description: 'Command loop: fgets input, tokenize, dispatch on the first token'
      preemerging: "There is no command loop."
      beginning: "Some commands are recognized, with hard-coded input or one handler missing."
      progressing: "Commands dispatch correctly, but an unknown or empty command is not handled."
      proficient: "A loop reads each command with fgets, tokenizes it, and calls CREATE, INSERT, SELECT, DELETE or DROP handlers from the first token, and reports an unknown command without crashing."
    - weight: 6
      description: 'Database file from argv[1]: argc check and create if missing'
      preemerging: "No database file is created."
      beginning: "A file is used, but its name is hard-coded."
      progressing: "The database file is named from argv[1], but the argc check or the create-if-missing case is incomplete."
      proficient: "argc is checked, a message and nonzero exit result when the name is missing, and the database named by argv[1] is created when it does not exist and reloaded when it does."
    - weight: 10
      description: 'CREATE TABLE and DROP TABLE: multiple tables per database'
      preemerging: "Tables cannot be created or dropped."
      beginning: "CREATE works, but DROP is missing or leaks, or the reverse."
      progressing: "Both commands work for one table, but several tables or the saved file are handled wrongly."
      proficient: "CREATE TABLE TableName FIELDS [..] makes a table with its field names, several tables can coexist, DROP TABLE removes one and frees its memory, and both are saved to the file."
    - weight: 10
      description: 'INSERT INTO: values stored in field order'
      preemerging: "INSERT is not implemented."
      beginning: "Rows insert only for some tables, or values go to the wrong fields."
      progressing: "Rows insert correctly, but a wrong value count or a missing table is not handled."
      proficient: "INSERT INTO TableName (v1,v2,...) adds a row with each value in its field, rejects a wrong number of values with a message, and the row persists after restart."
    - weight: 10
      description: "SELECT * FROM table WHERE field=value"
      preemerging: "SELECT is not implemented."
      beginning: "SELECT prints rows, but the WHERE filter is wrong or works for only the first field."
      progressing: "Matching rows print, but no match or an unknown field is not handled."
      proficient: "SELECT prints exactly the rows where the field equals the value, prints the field names, handles no matches and an unknown field, and works on any field."
    - weight: 8
      description: "DELETE FROM table WHERE field=value"
      preemerging: "DELETE is not implemented."
      beginning: "DELETE removes the wrong rows or all rows."
      progressing: "Matching rows are removed, but a non-match, an unknown field or the saved file is mishandled."
      proficient: "DELETE removes exactly the rows that match, leaves the others, frees their memory, and the change is saved to the file."
    - weight: 10
      description: "File format and file I/O with standard library calls only"
      preemerging: "Data is never written to or read from a file."
      beginning: "Data is saved, but not reloaded correctly, or outside libraries are used."
      progressing: "Saving and loading work, but the format is fragile (for example a value with a space or comma breaks it)."
      proficient: "The data is written and read back with fopen, fgets, fprintf, fread or the CSAPP functions (no CSV or JSON libraries), in a format you describe, and the database survives a restart."
    - weight: 6
      description: 'In-memory structures: malloc, free and no leaks'
      preemerging: "Fixed arrays are used and nothing is managed."
      beginning: "Memory is allocated, but most of it is never freed."
      progressing: "Memory is managed, with one small leak."
      proficient: "Tables and rows are malloc'ed structures that are freed on DROP, DELETE and exit, and valgrind shows no leaks or invalid accesses."
    - weight: 4
      description: 'Makefile: make, make run, make test, make clean'
      preemerging: "No Makefile is submitted."
      beginning: "One or two targets work; the others are missing or fail."
      progressing: "Three of the four targets work as described."
      proficient: "All four targets work as the Makefile Requirements table says, and make test runs a scripted set of commands and prints pass/fail output."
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
      proficient: "One Canvas submission in the format the assignment asks for (a zip with the .c and .h files, the Makefile, the README and a sample command script); every file and link opens on the first try."
    - weight: 6
      description: "Documentation"
      preemerging: "No README, and almost no comments in the code."
      beginning: "The documentation is thin: it restates the code or leaves out how to build and run it."
      progressing: "The documentation covers the main parts and how to build and run, with one gap or unclear passage."
      proficient: "Complete and clear: a README that gives your file format, how to build and run, the supported commands with an example of each, and comments at the non-trivial points. It explains what each part does and why."
    - weight: 4
      description: "All required files included"
      preemerging: "Half or more of the required items are missing or will not open."
      beginning: "One or two required items are missing or will not open."
      progressing: "Every required item is present, but one is incomplete, for example an empty section or an unfinished file."
      proficient: 'Every required item is present, complete and opens: the source files, Makefile, README and the sample command script used by make test.'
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
      proficient: "Parsing, table logic and file I/O are in separate functions or files, in a logical order, with a sample script and README at the top; order, indentation and formatting are consistent, and a reader finds each part without asking."
    - weight: 3
      description: "Naming"
      preemerging: "Names the assignment specifies are ignored, and other names are cryptic or misleading (for example a.out, test1, x1, final2)."
      beginning: "Several names the assignment specifies are not used (the database file is named from argv[1], the commands match the page's spelling, and functions are named for what they do), or many other names are unclear, and some are cryptic single letters."
      progressing: "The names the assignment specifies are used, and other names are descriptive, with a few exceptions or one inconsistency."
      proficient: "The names the assignment specifies are used exactly (the database file is named from argv[1], the commands match the page's spelling, and functions are named for what they do); every other name is descriptive and follows one reasonable convention of your choosing, applied consistently, and any commits have meaningful messages."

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

tags:
  - minidb
  - files

---

> **Core Concepts.** A database is structured bytes on disk plus code that seeks, reads and writes them. This is the same file abstraction as in the [File I/O assignment](FileIO) and, inside the kernel, in the [Kernel Data Structures reference](../KernelDataStructures#part-3-reading-file-data-structures).

## What to Do

You write a mini-database program in C. Use any file format you like (flat file, CSV, JSON, XML, binary or your own), but write it with only the standard library file calls: no CSV or JSON libraries. The CSAPP file I/O functions are allowed. Work alone. Plan on eight to ten hours.

Your program must accept these commands:

- `CREATE TABLE TableName FIELDS [Field1,Field2,...]`
- `DROP TABLE TableName`
- `INSERT INTO TableName (value1,value2,value3)`
- `SELECT * FROM TableName WHERE field1=value1`
- `DELETE FROM TableName WHERE field1=value1`

Read each command with `fgets(buf, 1024, stdin);`, where `buf` is `malloc`ed to 1024 bytes.

### Step 1: Define the In-Memory Structures

Keep the database in memory as linked lists, and write functions to load it from a file and save it back. It is fine to `remove(filename)` and re-create the file on every run. Here are the structures:

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Field {
    char* name;
    char* value;
    struct Field* next;
} Field;

typedef struct Record {
    Field* fields;
    struct Record* next;
} Record;

typedef struct Table {
    char* name;
    Record* records;
    struct Table* next;
} Table;
```

These functions start the `CREATE TABLE` and `INSERT` commands. `DROP TABLE` frees a table's data. `createTable` does not yet store the field names, so you will extend it.

```c
void createTable(Table** head, char* name, char** fields, int numFields) {
    Table* table = (Table*)malloc(sizeof(Table));
    table->name = strdup(name);
    table->records = NULL;
    table->next = *head;
    *head = table;
}

void insertIntoTable(Table* head, char* tableName, char** values, int numValues) {
    // Find the table
    Table* table = head;
    while (table != NULL && strcmp(table->name, tableName) != 0) {
        table = table->next;
    }
    if (table == NULL) return; // Table not found

    // Create a new record
    Record* newRecord = (Record*)malloc(sizeof(Record));
    newRecord->fields = NULL;
    newRecord->next = table->records;
    table->records = newRecord;

    // Add fields to the record
    for (int i = 0; i < numValues; i++) {
        Field* newField = (Field*)malloc(sizeof(Field));
        newField->name = NULL; // In this simplified version, field names are not stored
        newField->value = strdup(values[i]);
        newField->next = newRecord->fields;
        newRecord->fields = newField;
    }
}
```

Call them like this:

```c
Table* head = NULL;

// Example usage
char* fields[] = {"Field1", "Field2", "Field3"};
createTable(&head, "TableName", fields, 3);

char* values[] = {"Value1", "Value2", "Value3"};
insertIntoTable(head, "TableName", values, 3);
```

### Step 2: Read and Run Commands

1. Check that `argc` is at least 2 at the start of `main`. If not, print an error and return a nonzero value. The database name is `argv[1]`.
2. Read a command with `fgets`.
3. Tokenize it. The first token is the command (`CREATE`, `SELECT` and so on).
4. Call the matching function. Build its parameters from the rest of the tokens. For `CREATE`, `malloc` an array of strings and put each field name in it.
5. Write the database to a file named `argv[1]` from the linked lists. Replacing the file each run is fine.

Get `CREATE` and `INSERT` working first, then `SELECT`, then `DELETE` and `DROP`.

## Makefile

Include a `Makefile` that builds and tests your program. A shell script of test cases that the Makefile calls is fine.

| Target | What it does |
| --- | --- |
| `make` | Compiles your program with no errors. |
| `make run` | Builds if needed and runs a sample query. |
| `make test` | Builds if needed and runs a scripted set of commands, printing pass or fail. |
| `make clean` | Removes executables, object files, generated data files and core dumps. |

## What to Turn In

Make one Canvas submission. You work on your own.

1. One zip file with these at the top level:
   - Your `.c` and `.h` files.
   - `Makefile` with the targets above.
   - `README` that says how to build and run and what output to expect.
   - The sample command script that `make test` runs.
2. Use the exact names this page gives. Name everything else clearly and the same way throughout.
3. Leave out compiled files, core dumps, editor and OS files (`.DS_Store`, `*.swp`), old copies and large data files. If you submit a GitHub repository, add a `.gitignore` for them.

## How It Is Graded

The rubric at the bottom of this page has one row for each command and the file handling, then rows for turning it in on time, documenting it, including every file, leaving out extras, organization and naming. Read the Proficient column before you submit.

## Self-Check

- Run a script that creates two tables, inserts three rows into each, selects and deletes one row, and drops one table. Check the saved file after each step.
- Run with no `argv[1]`. It should print an error and exit.
- Run `valgrind ./yourprogram` on a short session. It should report no leaks and no invalid reads.
- `make clean` leaves only your source files.

## Helpful Utility Functions

### Tokenizing a String

This is the same `tokenize` function as in the File I/O assignment. It splits a string on a set of delimiters and returns the tokens and their count.

<!-- run: id=cs376-asmt-minidb-1 viz=c -->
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
[Visualize this example](https://billjr99.github.io/Ursinus-CS376/viz/#cs376-asmt-minidb-1) <!-- code-viz link -->

### Comparing Two Strings

`strcmp` returns `0` when two strings are equal:

<!-- run: id=cs376-asmt-minidb-2 viz=c -->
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
[Visualize this example](https://billjr99.github.io/Ursinus-CS376/viz/#cs376-asmt-minidb-2) <!-- code-viz link -->
