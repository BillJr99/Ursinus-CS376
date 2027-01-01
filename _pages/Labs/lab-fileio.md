---
layout: assignment
permalink: Labs/FileIO
title: "CS376: Operating Systems - File I/O"

info:
  coursenum: CS376
  purpose: "Store fixed-size records in a file and find them by number or by search. You practice fwrite, fread and fseek on a flight logbook."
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
      preemerging: "No README, and almost no comments in the code."
      beginning: "The documentation is thin: it restates the code or leaves out how to build and run it."
      progressing: "The documentation covers the main parts and how to build and run, with one gap or unclear passage."
      proficient: "Complete and clear: a README that explains the record layout, how to build and run, and example use of add, search and print, plus comments at the non-trivial points. It explains what each part does and why."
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

> **Core Concepts.** When you `fwrite` and `fread` fixed-size records and `fseek` to a record by number, you use the file offset that the kernel tracks in `struct file`. To see the kernel side, read [Part 3 of the Kernel Data Structures reference](../KernelDataStructures#part-3-reading-file-data-structures).

## What to Do

You build a Flight Logbook for pilots. It stores flights in a file, one fixed-size record per flight. Each record holds the date, aircraft type, departure, arrival, flight time and remarks. Work alone. Plan on three to four hours.

1. Let the user add a flight log. Fill in a structure from what they type, and append it to the file.
2. Let the user search by date. Read each record from the file, compare the date as a string and print the records that match.
3. Let the user print one record by number. Seek to the record (multiply the number by the size of the structure) and print it.

Add the three pieces in this order. Test each before you move on.

### Step 1: Define the Record

A `struct` of character arrays is the record. Pick each length to fit the largest value you expect:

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

### Step 2: Add a Log

This function reads each field, fills a `FlightLog` and appends it. It opens the file in append binary mode. In your own version, check the input before you save it:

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

### Step 3: Search by Date

Read every record in turn and compare its date with the one the user typed:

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

### Step 4: Print One Record

Move to the record with `fseek` before you read it:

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

### Why There Is No Deep Copy Here

If a struct holds a `char*`, `fwrite` copies only the address, not the text. That is a shallow copy. A deep copy writes each field's actual data, one field at a time, and reads it back the same way. `FlightLog` holds fixed-size character arrays, so the bytes of each string live inside the struct, and no deep copy is needed.

### Reliable I/O

A `read` or `write` can transfer fewer bytes than you asked for. The `rio_readn` and `rio_writen` functions in `csapp.c` and `csapp.h` handle this. They are described, with examples and the compile command, in the [File I/O assignment](../Assignments/FileIO#using-the-csapp-reliable-io-functions). Using them is optional.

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

### Makefile

Every target below must exist.

| Target | What it does |
| --- | --- |
| `make` | Compiles your program (with `csapp.c` if used) with no errors. |
| `make run` | Builds if needed and runs the logbook interactively. |
| `make test` | Builds if needed and runs tests that add, search and print records, printing pass or fail. |
| `make clean` | Removes executables, object files, generated log files and core dumps. |

## What to Turn In

Make one Canvas submission. You work on your own.

1. One zip file with these at the top level:
   - Your `.c` files.
   - `csapp.c` and `csapp.h`, if you used them.
   - `Makefile` with the targets above.
   - `README` that says how to build and run and what output to expect.
2. Use the exact names this page gives. Name everything else clearly and the same way throughout.
3. Leave out compiled files, core dumps, editor and OS files (`.DS_Store`, `*.swp`), old copies and large data files. If you submit a GitHub repository, add a `.gitignore` for them.

## How It Is Graded

The rubric at the bottom of this page has one row for the record, adding, searching and printing, then rows for turning it in on time, documenting it, including every file, leaving out extras, organization and naming. Read the Proficient column before you submit.

## Self-Check

- Add three flights, then search for a date that matches two of them. Both should print.
- Print record 1 and record 3. Each should show the right flight.
- Ask for a record that does not exist. The program should say it failed, not crash.
- `make clean` leaves only your source files.
