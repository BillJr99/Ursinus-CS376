---
layout: assignment
permalink: Assignments/MiniDB
title: "CS376: Operating Systems - Mini Database"

info:
  coursenum: CS376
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
      preemerging: "No README, and the code has almost no comments."
      beginning: 'The documentation is present but thin: it restates the code or leaves out how to build and run it (expected: a README that gives your file format, how to build and run, the supported commands with an example of each, and comments at the non-trivial points).'
      progressing: 'Documentation covers the main parts and how to build and run, with one gap or unclear passage (expected: a README that gives your file format, how to build and run, the supported commands with an example of each, and comments at the non-trivial points).'
      proficient: 'Complete and clear: a README that gives your file format, how to build and run, the supported commands with an example of each, and comments at the non-trivial points. It says what each part does and why, how to build and run, and what output to expect.'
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

> **Core Concepts - why this matters.** This assignment reinforces the essential OS topics of *persistent storage*, *file-based data structures*, and *serialization/deserialization* across the file-system interface. A database is ultimately just structured bytes on disk plus code that seeks, reads, and writes them - the same file abstraction explored in the [File I/O assignment](FileIO) and, on the kernel side, in the [Kernel Data Structures reference](../KernelDataStructures#part-3-reading-file-data-structures).

In this assignment, you will write a mini-database program in the C language that uses basic file I/O.  You may choose any file format you like, including flat file, XML, JSON, comma separated values, binary files, or a format of your own choosing, but you must support the following:

- Some SQL-like operations, namely:
  - `SELECT * FROM TableName WHERE field1=value1`
  - `DELETE FROM TableName WHERE field1=value1`
  - `INSERT INTO TableName (value1,value2,value3)`
  
- Creation and deletion of multiple tables per database:
  - `CREATE TABLE TableName FIELDS [Field1,Field2,...]`
  - `DROP TABLE TableName`

You must use only the standard library file operations (no CSV or json libraries, etc.).  You may use the CSAPP file I/O libraries.  To read a string from the console, you can use the line `fgets(buf, 1024, stdin);` from `stdio.h`, assuming that `buf` is `malloc`'ed to `1024` bytes. 

## Getting Started

Begin by defining a database structure in memory.  You will write functions to read text from a file into this data structure (using `malloc`), and to loop over and write the contents of this data structure to a file.  It's ok to delete the file using `remove(filename)` and re-create the file each time.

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

You can use this code to manipulate the data structure using the `CREATE TABLE`, `SELECT`, `DELETE`, and `INSERT` commands.  To `DROP` a table, simply free the data in the structure.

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

You can call these functions as follows:

```c
Table* head = NULL;

// Example usage
char* fields[] = {"Field1", "Field2", "Field3"};
createTable(&head, "TableName", fields, 3);

char* values[] = {"Value1", "Value2", "Value3"};
insertIntoTable(head, "TableName", values, 3);
```

### What to Do

1. Read the input command from the user using the `fgets` function.  
2. Tokenize this `char*` to determine the command (which will be the first token in the list).  
3. Compare it to the different commands (i.e., `CREATE`, `SELECT`), and call the appropriate function.  
4. These functions take parameters that you will be able to produce from the rest of the tokens.  For example, for a `CREATE`, you will have the list of fields at the end of the statement.  You can `malloc` an array of strings and populate that array with each string in the list.
5. Create a file named the database name (which you got from `argv[1]`; being careful to check that `argc` is at least 2 at the beginning of main, and printing and error message and returning a non-zero value if it is not).  It's ok to replace this file each time you run the program.  Write the contents of the file from the linked list.

## What to Turn In

Make one Canvas submission for this assignment. You work on your own unless the page says otherwise.

1. A single zip file (name it clearly), with the files below at one level (no extra enclosing folders):
   - Your `.c` and `.h` files
   - `Makefile` with the targets in the table below
   - `README` that says how to build and run and what output to expect
   - The sample command script that `make test` runs
2. Where this page names a file, use that exact name. Otherwise name files clearly and use the same convention throughout.
3. Leave out build output and compiled files (object files, executables, core dumps), editor and OS files such as `.DS_Store` and `*.swp`, old copies, and large data files. If you submit a GitHub repository instead of a zip, add a `.gitignore` for these files.

## Makefile

Be sure to include a Makefile with your submission that builds and tests your program.  If you prefer, you can include a shell script of test cases that you execute via the Makefile.

### Makefile Requirements

Your submission must include a `Makefile` supporting the following standard targets:

| Target       | What it must do                                                                    |
| ------------ | ---------------------------------------------------------------------------------- |
| `make`       | Compile your program with no errors.                                               |
| `make run`   | Build if needed and run your program against a representative sample query.         |
| `make test`  | Build if needed and run your test cases (e.g., a scripted set of SQL-like commands), printing observable pass/fail output. |
| `make clean` | Remove all executables, object files, generated data files, and core dumps.        |

## Helpful Utility Functions

### Tokenizing a String

You can use the `strtok` function to tokenize a string.  Here is a function that dynamically allocates (and re-allocates) an array of tokens given an input string, a string of possible delimiters, and an integer representing the number of tokens found (passed as a pointer so that updates are seen in the `main` function).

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

You can compare two strings using the `strcmp` function, which returns `0` when the strings are equal.  Here is an example:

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
