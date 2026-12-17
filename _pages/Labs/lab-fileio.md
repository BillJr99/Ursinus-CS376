---
layout: assignment
permalink: Labs/FileIO
title: "CS376: Operating Systems - File I/O"

info:
  coursenum: CS376
  points: 100
  goals:
    - Create and modify files using the C standard I/O interface

  rubric:
    - weight: 8
      description: "FlightLog data structure with the six fields"
      preemerging: "No struct is defined."
      beginning: "One or two required fields are missing."
      progressing: "The struct has all fields, but one has a size that truncates normal input."
      proficient: "A struct holds date, aircraft type, departure, arrival, flight time and remarks, using fixed-size character arrays (or field-by-field I/O) sized for the expected input."
    - weight: 14
      description: 'Add new flight logs: prompt, validate and append to the file'
      preemerging: "Records cannot be added."
      beginning: "Records are written, but the file is overwritten each time."
      progressing: "Records are appended, but input is not validated or one long value overflows."
      proficient: "The user enters each field, the input is checked (empty or too-long values rejected with a message), and the record is appended to the file so earlier records are kept."
    - weight: 12
      description: 'Search by date: read each record and print matches'
      preemerging: "Search is not implemented."
      beginning: "Search reads the file, but prints all records or only the first match."
      progressing: "Matches print, but the no-match message is missing or one match is skipped."
      proficient: "The program reads every record from the file, compares the date string to the input, and prints the full record for each match, with a message when none match."
    - weight: 12
      description: 'Print record N: fseek by record number times struct size'
      preemerging: "Record lookup by number is missing."
      beginning: "A record prints, but the offset is wrong, so the wrong record appears."
      progressing: "The right record prints, but a bad number is not handled."
      proficient: "The user gives a record number, the program multiplies it by the struct size, seeks there, reads one record and prints it, and handles a number past the end of the file."
    - weight: 8
      description: 'Deep copy: no pointer values written to the file'
      preemerging: "The file does not hold usable records."
      beginning: "A struct with pointers is written whole, so the file holds addresses."
      progressing: "Content is stored, but a restart shows one wrong or partial field."
      proficient: "Records are stored by content (fixed arrays or one read or write per field), no raw pointer is written to the file, and the program reads back what it wrote after a restart."
    - weight: 4
      description: 'Reliable reads and writes: rio_readn and rio_writen or short-count handling'
      preemerging: "Return values are ignored."
      beginning: "Some return values are checked."
      progressing: "Reads and writes are checked, but short counts are not handled."
      proficient: "Reads and writes use rio_readn and rio_writen (or loops that handle short counts) and check return values."
    - weight: 8
      description: "Interactive menu loop and persistence"
      preemerging: "There is no way to choose an action."
      beginning: "Each run does one fixed action."
      progressing: "The menu works, but exits after one action or mishandles a bad choice."
      proficient: "The program offers add, search and print choices in a loop until the user quits, and the log file persists between runs."
    - weight: 6
      description: 'Makefile: make, make run, make test, make clean'
      preemerging: "No Makefile is submitted."
      beginning: "One or two targets work; the others are missing or fail."
      progressing: "Three of the four targets work as described."
      proficient: "All four targets work as the Makefile Requirements table says, and make test adds, searches and prints records and shows pass/fail output."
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
      proficient: "One Canvas submission in the format the assignment asks for (a zip with the .c file(s), csapp.c and csapp.h if used, the Makefile and the README); every file and link opens on the first try."
    - weight: 6
      description: "Documentation"
      preemerging: "No README, and the code has almost no comments."
      beginning: 'The documentation is present but thin: it restates the code or leaves out how to build and run it (expected: a README that explains the record layout, how to build and run, and example use of add, search and print, plus comments at the non-trivial points).'
      progressing: 'Documentation covers the main parts and how to build and run, with one gap or unclear passage (expected: a README that explains the record layout, how to build and run, and example use of add, search and print, plus comments at the non-trivial points).'
      proficient: 'Complete and clear: a README that explains the record layout, how to build and run, and example use of add, search and print, plus comments at the non-trivial points. It says what each part does and why, how to build and run, and what output to expect.'
    - weight: 4
      description: "All required files included"
      preemerging: "Half or more of the required items are missing or will not open."
      beginning: "One or two required items are missing or will not open."
      progressing: "Every required item is present, but one is incomplete, for example an empty section or an unfinished file."
      proficient: 'Every required item is present, complete and opens: the source, csapp.c and csapp.h if used, Makefile and README.'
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
      proficient: "Struct definition, add, search and print functions are separate and in logical order, with the Makefile and README at the top level; order, indentation and formatting are consistent, and a reader finds each part without asking."
    - weight: 3
      description: "Naming"
      preemerging: "Names the assignment specifies are ignored, and other names are cryptic or misleading (for example a.out, test1, x1, final2)."
      beginning: "Several names the assignment specifies are not used (the FlightLog struct with the page's field names and function names that say add, search and print), or many other names are unclear, and some are cryptic single letters."
      progressing: "The names the assignment specifies are used, and other names are descriptive, with a few exceptions or one inconsistency."
      proficient: "The names the assignment specifies are used exactly (the FlightLog struct with the page's field names and function names that say add, search and print); every other name is descriptive and follows one reasonable convention of your choosing, applied consistently, and any commits have meaningful messages."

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

> **Core Concepts - why this matters.** This lab reinforces the essential OS topic of *file organization and record-oriented I/O*. As you `fwrite`/`fread` fixed-size records and `fseek` to a record by number, you are exercising the file offset that the kernel tracks in `struct file`. To connect this user-space work to the kernel structures underneath, read [Part 3 of the Kernel Data Structures reference](../KernelDataStructures#part-3-reading-file-data-structures).

The goal is to create a simple Flight Logbook System that allows users (pilots) to store and manage their flight records. This system should enable the addition, modification, viewing, and searching of flight logs. Each log entry will represent a flight, containing details such as date, aircraft type, departure and arrival locations, flight time, and any remarks.

Begin by creating a data structure that stores the following items:

- Date
- Aircraft Type
- Departure
- Arrival
- Flight Time
- Remarks

## What to Do

1. Allow users to add new flight logs by entering the details above.  Create a data structure containing these entries, and append that data structure to the file.
2. Allow the user to search for entries given a date (which you can compare as a string).  Read each data structure from the file and compare the data to the input, printing the record data if it matches.
3. Allow the user to print out a particular record number.  Seek to that record number (don't forget to multiply it by the size of each structure), and print the details at that entry.

## Getting Started

### Step 1: Define the Data Structure

First, we need to define a `struct` in C to represent each flight log entry. This struct will include fields for the date, aircraft type, departure and arrival locations, flight time, and any remarks. Since C does not have built-in string types, we'll use character arrays for storing these details. The length of each array should be chosen to accommodate the expected maximum size of each field.

```c
#define MAX_DATE_LEN 11
#define MAX_AIRCRAFT_TYPE_LEN 32
#define MAX_LOCATION_LEN 64
#define MAX_FLIGHT_TIME_LEN 6
#define MAX_REMARKS_LEN 256

typedef struct {
    char date[MAX_DATE_LEN];
    char aircraftType[MAX_AIRCRAFT_TYPE_LEN];
    char departure[MAX_LOCATION_LEN];
    char arrival[MAX_LOCATION_LEN];
    char flightTime[MAX_FLIGHT_TIME_LEN];
    char remarks[MAX_REMARKS_LEN];
} FlightLog;
```

### Step 2: Implement Add, Search, and Print Functions

### Adding New Flight Logs

To add a new flight log, we'll need a function that accepts user input for each field, creates a `FlightLog` `struct`, and appends it to a file. It's crucial to perform validation on user inputs to ensure data integrity.

```c
void addFlightLog(const char* filename) {
    FlightLog log;

    printf("Enter date (DD/MM/YYYY): ");
    scanf("%10s", log.date);
    printf("Enter aircraft type: ");
    scanf("%31s", log.aircraftType);
    printf("Enter departure location: ");
    scanf("%63s", log.departure);
    printf("Enter arrival location: ");
    scanf("%63s", log.arrival);
    printf("Enter flight time (HH:MM): ");
    scanf("%5s", log.flightTime);
    printf("Enter remarks: ");
    scanf(" %255[^\n]", log.remarks); // The space before % is to consume any newline left in the input buffer

    FILE *file = fopen(filename, "ab"); // Open the file in append binary mode
    if (file != NULL) {
        fwrite(&log, sizeof(FlightLog), 1, file);
        fclose(file);
    } else {
        printf("Failed to open the file.\n");
    }
}
```

### Searching Flight Logs by Date

To search for entries by date, iterate over each `FlightLog` entry in the file, comparing the input date with the date in the log.

```c
void searchFlightLogsByDate(const char* filename, const char* targetDate) {
    FILE *file = fopen(filename, "rb");
    FlightLog log;

    if (file == NULL) {
        printf("Failed to open the file.\n");
        return;
    }

    while(fread(&log, sizeof(FlightLog), 1, file)) {
        if (strcmp(log.date, targetDate) == 0) {
            // Print the matching log details
            printf("Match found: %s, %s, %s -> %s, %s, %s\n", log.date, log.aircraftType, log.departure, log.arrival, log.flightTime, log.remarks);
        }
    }

    fclose(file);
}
```

### Printing a Particular Record

To print a specific record by its number, calculate the byte offset in the file and use fseek to navigate to the correct position before reading the log entry.

```c
void printFlightLog(const char* filename, int recordNumber) {
    FILE *file = fopen(filename, "rb");
    FlightLog log;

    if (file == NULL) {
        printf("Failed to open the file.\n");
        return;
    }

    fseek(file, (recordNumber - 1) * sizeof(FlightLog), SEEK_SET);
    if (fread(&log, sizeof(FlightLog), 1, file)) {
        // Print the log details
        printf("Record %d: %s, %s, %s -> %s, %s, %s\n", recordNumber, log.date, log.aircraftType, log.departure, log.arrival, log.flightTime, log.remarks);
    } else {
        printf("Failed to read the record.\n");
    }

    fclose(file);
}
```

## Making a Deep Copy

When you write the contents of a struct, be careful if that struct contains `char*` data or other pointers.  `write` will simply write the address, and not the data!  This is called a **shallow copy**.  To perform a **deep copy**, you should `write` the actual fields of the struct one-by-one, and `read` them in the same way.  So, you'd have one `read` or `write` for each field of the `struct`.

In the provided code snippets, a deep copy issue is inherently avoided by using fixed-size character arrays instead of pointer-based strings (`char*`). This design choice ensures that when instances of `FlightLog` are written to or read from a file, the actual content of these arrays is directly handled, thus preserving the integrity of the data without the risks associated with shallow copies.

## Using the CSAPP Reliable I/O Functions

To deal with short counts, you can use the built-in loops of `rio_readn` and `rio_writen` in the `csapp.c` and `csapp.h` file.  The `rio_readn` and `rio_writen` functions are part of the Robust I/O (RIO) package provided by the "Computer Systems: A Programmer's Perspective" (CS:APP) textbook. These functions are designed to handle the complexities and potential partial read/write issues associated with Unix I/O operations known as **short counts**. They provide a more reliable way to perform reading and writing operations on files, network sockets, and other I/O channels.  They are designed to mirror the standard `read` and `write` functions, and work as follows:

- `rio_readn`: This function attempts to read n bytes from a file descriptor into a user buffer. It deals with the partial read problem by continuing to read until all n bytes have been read or an end-of-file (EOF) is reached.
- `rio_writen`: Conversely, this function writes n bytes from a user buffer to a file descriptor. It addresses the partial write issue by continuing to write until all n bytes have been written.

### Using `rio_readn`

```c
#include "rio.h"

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
#include "rio.h"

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
| `make run`   | Build if needed and run your flight-log program interactively.                        |
| `make test`  | Build if needed and run your test cases (e.g., add, search, and print records), printing observable pass/fail output. |
| `make clean` | Remove all executables, object files, generated log files, and core dumps.           |

## What to Turn In

Make one Canvas submission for this assignment. You work on your own unless the page says otherwise.

1. A single zip file (name it clearly), with the files below at one level (no extra enclosing folders):
   - Your `.c` source file or files
   - `csapp.c` and `csapp.h`, if you used them
   - `Makefile` with the targets in the Makefile Requirements table above
   - `README` that says how to build and run and what output to expect
2. Where this page names a file, use that exact name. Otherwise name files clearly and use the same convention throughout.
3. Leave out build output and compiled files (object files, executables, core dumps), editor and OS files such as `.DS_Store` and `*.swp`, old copies, and large data files. If you submit a GitHub repository instead of a zip, add a `.gitignore` for these files.
