---
layout: assignment
permalink: Assignments/FAT
title: "CS376: Operating Systems - FAT File System"

info:
  coursenum: CS376
  purpose: "Read a FAT12 floppy image byte by byte, list its files, and follow a file's chain of clusters. You see how a file system lays files out on disk."
  points: 100
  goals:
    - Develop a comprehensive understanding of the FAT12 file system, encompassing its structure, organization, and key components, including reserved sectors, FATs, and the root directory.
    - Apply analytical skills to interact with a file system at the binary level, involving the calculation of offsets, interpretation of binary data, and utilization of tools like hexdump for scrutinizing directory entries.
    - Demonstrate the ability to create functional programs capable of enumerating all files within a FAT12 disk image and extracting their contents to the local filesystem.
    - Employ principles of code modularity and best practices in program development, encompassing the creation of structured helper functions, adherence to coding standards, and the efficient handling of data.
    - Apply problem-solving skills and critical thinking to address challenges associated with little-endian representation, parsing 12-bit entries, and potential exploration of advanced tasks such as subdirectory support, while critically evaluating program design and performance.

  first_draft:
    description: "A short first draft, scored 1 to 3 in each category. Submit it by its due date and use the feedback in your final draft."
    rubric:
      - description: "Plan"
        one: "No plan yet."
        two: 'A plan with gaps: some steps, but not how you will test them.'
        three: 'A clear plan: the steps, the data you need, and how you will check it works.'
      - description: "Boot sector read"
        one: "The boot sector is not read."
        two: "The boot sector is read, but several fields are wrong."
        three: "The boot sector is read with the struct and its key fields print correctly."
      - description: "Root directory listing"
        one: "No directory entries are listed."
        two: "Some entries are listed, with wrong names or dates, or the offset is off."
        three: "The root directory is located and entries are listed for the sample image."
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
        two: 'Some comments or notes, but they restate the code or skip how to run it, or several names are unclear. Expected: comments on the offset arithmetic and what is left to do, and BootStrapSector.h as the page names it.'
        three: 'Comments or notes explain what exists, what is missing, and how to run it, and names follow the assignment where it specifies them and are descriptive and consistent elsewhere. Expected: comments on the offset arithmetic and what is left to do, and BootStrapSector.h as the page names it.'
      - description: "Files and organization"
        one: "Files are missing or dumped together with build output or old copies."
        two: 'The main files are present, with a few stray or misplaced items. Expected: your .c and .h files, Makefile and notes.'
        three: 'Only the files needed for the draft are included, in a clear layout. Expected: your .c and .h files, Makefile and notes.'
  rubric:
    - weight: 8
      description: 'Boot sector structure: BootStrapSector.h read with fread'
      preemerging: "The boot sector is not read, or values are hard-coded."
      beginning: "Some boot sector fields are printed, but several are wrong or read byte by byte without the struct."
      progressing: "The struct is read, but one multi-byte value is combined in the wrong byte order."
      proficient: "A header defines the boot sector struct, it is read with one fread, and multi-byte fields (bytes per sector, reserved sectors, FAT count, sectors per FAT, root entries) are combined correctly from their bytes."
    - weight: 7
      description: 'Root directory offset: reserved sectors plus FATs, then fseek'
      preemerging: "The root directory is not located."
      beginning: "An offset is computed, but it is off, so entries are read from the wrong place."
      progressing: "The offset is right for samplefat.bin, but is hard-coded in part or breaks on another image."
      proficient: "The root directory offset is computed from the boot sector values (reserved sectors plus number of FATs times sectors per FAT, times bytes per sector) and fseek reaches it correctly."
    - weight: 8
      description: 'msdosdir listing: valid entries in 8.3 form'
      preemerging: "No file listing is produced."
      beginning: "Some entries are listed, but empty or deleted entries appear, or names are garbled."
      progressing: "Most entries are listed, but a name or extension is formatted wrongly, or one valid entry is skipped."
      proficient: "Every in-use root entry is listed with its name and extension, empty and deleted entries are skipped, and the output for samplefat.bin matches the page's example."
    - weight: 7
      description: "Converting date, time and size fields"
      preemerging: "Raw numbers are printed with no conversion."
      beginning: "Only one of date, time or size is converted correctly."
      progressing: "Dates and sizes are right in most cases, with one field (for example seconds or the year base) wrong."
      proficient: "The packed date and time fields are converted to year, month, day, hour, minute and second, and the 4-byte size is converted correctly, for every listed entry."
    - weight: 9
      description: 'Following the FAT cluster chain: 12-bit entries to end-of-chain'
      preemerging: "The FAT is not read, or chains are not followed."
      beginning: "A chain is followed for a simple case, but it does not stop at the end-of-chain marker or reads the wrong entries."
      progressing: "The chain is followed correctly for most files, but the odd or even unpacking is wrong for some entries."
      proficient: "Given a starting cluster, the code reads each 12-bit FAT entry (even and odd cases unpacked correctly) and follows the chain until an end-of-chain value (0xFF8 to 0xFFF)."
    - weight: 13
      description: "Capstone task (your choice of undelete, fsck-style verifier or defragmenter)"
      preemerging: "No capstone option is implemented, or it does not run."
      beginning: "The option is started and follows chains, but its result is incomplete or wrong on the sample image."
      progressing: "The option works for the main case, but misses one required report or case (for example lost clusters, or a file that spans many clusters)."
      proficient: 'The one option you chose works as its section describes, runs on the sample image, and shows its result: undelete recovers a deleted file''s bytes into a new file with a replacement first letter; the verifier reports chain lengths, cross-linked and lost clusters; the defragmenter reports each file''s fragmentation.'
    - weight: 4
      description: 'Modular design: helper functions and header files'
      preemerging: "All logic is in one long main with copied blocks."
      beginning: "A few helpers exist, but most logic sits in main."
      progressing: "Some helpers exist, but one function still does several jobs."
      proficient: "The code is split into helper functions and headers (for example read boot sector, read directory entry, next cluster), each doing one job, and main reads as a short outline."
    - weight: 6
      description: 'Makefile: make, make run, make test, make clean'
      preemerging: "No Makefile is submitted."
      beginning: "One or two targets work; the others are missing or fail."
      progressing: "Three of the four targets work as described."
      proficient: "All four targets work as the Makefile Requirements table says, and make test runs against the sample image and prints pass/fail output."
    - weight: 5
      description: "Submitted on time"
      preemerging: "Submitted after the deliverable closed (more than 10 days late, or in finals week), or never submitted."
      beginning: "Submitted 4 to 10 days after the due date, so the late penalty of 10% per day is 40% or more."
      progressing: "Submitted 1 to 3 days after the due date, so a late penalty of 10% to 30% applies."
      proficient: "Submitted on or before the due date and time, with no late penalty."
    - weight: 4
      description: "Submission logistics"
      preemerging: "Nothing usable reaches Canvas, or the submission cannot be opened."
      beginning: 'Several directions are not followed: for example the wrong file type, work split across repeated or separate submissions, or a source file, a header, the Makefile or the README missing from the submission.'
      progressing: "One submission in the right place, with one small slip, such as a file that needs renaming or a link that does not open."
      proficient: "One Canvas submission in the format the assignment asks for (a zip with the source files, headers, Makefile and README, without the disk image if it is a course file); every file and link opens on the first try."
    - weight: 6
      description: "Documentation"
      preemerging: "No README, and almost no comments in the code."
      beginning: "The documentation is thin: it restates the code or leaves out how to build and run it."
      progressing: "The documentation covers the main parts and how to build and run, with one gap or unclear passage."
      proficient: "Complete and clear: a README that says how to build and run the listing and your capstone option, what output to expect, and which option you chose, plus comments at the non-trivial points such as offset arithmetic. It explains what each part does and why."
    - weight: 4
      description: "All required files included"
      preemerging: "Half or more of the required items are missing or will not open."
      beginning: "One or two required items are missing or will not open."
      progressing: "Every required item is present, but one is incomplete, for example an empty section or an unfinished file."
      proficient: 'Every required item is present, complete and opens: main.c, BootStrapSector.h and any other headers, the capstone code, Makefile, and README.'
    - weight: 3
      description: "Nothing extraneous"
      preemerging: 'The real files are buried in clutter: build output, compiled binaries, virtual environments, large data or old copies.'
      beginning: "Several unneeded items are included, such as object files, core dumps, editor or OS files (.DS_Store, *.swp) or duplicate copies."
      progressing: "One or two stray items are included, for example one compiled binary or a backup file."
      proficient: 'Only the required files are included: no build output, compiled files, core dumps, editor or OS files, duplicate or old copies, large data files, or secrets.'
    - weight: 3
      description: "Organization"
      preemerging: "Files are dumped without structure, or one file mixes unrelated work so a reader cannot find anything."
      beginning: 'A structure exists but is inconsistent: the source is hard to follow, or indentation and formatting change from file to file.'
      progressing: "The layout is clear, with one inconsistency in order, indentation or file placement."
      proficient: "Headers, the listing code and the capstone code are in clearly separate files or sections, in a logical order; order, indentation and formatting are consistent, and a reader finds each part without asking."
    - weight: 3
      description: "Naming"
      preemerging: "Names the assignment specifies are ignored, and other names are cryptic or misleading (for example a.out, test1, x1, final2)."
      beginning: "Several names the assignment specifies are not used (BootStrapSector.h as given, msdosdir for the listing, and descriptive names for the helper functions and the chosen capstone program), or many other names are unclear, and some are cryptic single letters."
      progressing: "The names the assignment specifies are used, and other names are descriptive, with a few exceptions or one inconsistency."
      proficient: "The names the assignment specifies are used exactly (BootStrapSector.h as given, msdosdir for the listing, and descriptive names for the helper functions and the chosen capstone program); every other name is descriptive and follows one reasonable convention of your choosing, applied consistently, and any commits have meaningful messages."
    - weight: 10
      description: "Use of first-draft feedback"
      preemerging: "No sign that the first-draft feedback was read, and the revision does not mention it."
      beginning: "The feedback is mentioned, but the revision changes little."
      progressing: "The revision changes things in response to the feedback, and a short note says what changed and why."
      proficient: "The revision responds to the feedback throughout, and a short reflection says what changed, what did not, and why."
  readings:
    - rlink: https://web.archive.org/web/20070524053621/https://alumnus.caltech.edu/~pje/dosfiles.html
      rtitle: "A description of the DOS File System"
    - rlink: https://web.archive.org/web/20110118073712/http://www.patersontech.com/Dos/Byte/InsideDos.htm
      rtitle: "An Inside Look at MS-DOS"
    - rlink: https://web.archive.org/web/20080212120457/http://home.no.net/tkos/info/fat.html
      rtitle: "File Allocation Table - How it Seems to Work"
    - rlink: https://www.win.tue.nl/%7Eaeb/linux/fs/fat/fat-1.html
      rtitle: FAT
    - rlink: https://www.ntfs.com/fat_systems.htm
      rtitle: "FAT File Systems.  FAT32, FAT16, FAT12"
    - rlink: https://web.archive.org/web/20080306063127/http://www.exegesis.uklinux.net/gandalf/encrypt/disk.htm
      rtitle: "Disk Structure"
    - rlink: https://web.archive.org/web/20250307200822/https://www.cs.drexel.edu/~johnsojr/2012-13/fall/cs370/resources/UnderstandingFAT12.pdf
      rtitle: "Understanding FAT12"
    - rlink: https://www.tavi.co.uk/phobos/fat.html
      rtitle: "A Tutorial on the FAT File System"

tags:
  - filesystems
  - fat

---

> **Core Concepts.** The File Allocation Table is a linked list of clusters stored in an array. It is the ancestor of every file system's block allocation, and the same intuition applies to the kernel file structures in the [Kernel Data Structures reference](../KernelDataStructures#part-3-reading-file-data-structures). You also practice parsing binary data and endianness.

## What to Do

We have been asked to recover data from floppies that use FAT12, an old Microsoft DOS file system. FAT12 has no long file names, so every name is up to 8 characters plus a 3 character extension. Each floppy was copied into one Unix file, but the data inside is still in the DOS format. Work alone. Plan on twelve to fifteen hours.

You read the MSDOS FAT12 specification and build:

1. **Required:** list the files on a disk image (`msdosdir`).
2. **Required, choose one:** a capstone tool that follows the FAT cluster chain. It is an undelete tool, an fsck-style chain verifier or a defragmenter (see [Capstone Task](#capstone-task-choose-one)). The three options use the same skill, so pick the one that interests you. You are not expected to do more than one.
3. **Extra credit:** extract the contents of every file to your local file system (`msdosextr`).

### Step 1: Plan Before You Code

Do not start by reading the binary. First decide what data structures you need. Below is a header for the boot sector. Its fields match the bytes of the sector, so reading the sector into the structure fills in the fields. You do not have to use it, and you will not need every field.

### Step 2: Read the Boot Sector

Save this as `BootStrapSector.h` and `#include` it from `main.c`:

```
/**
 * BootStrapSector is the first 512 bytes of the FAT.
 * Two byte fields are little-endian
 *
 * The format of this sector is:
 * byte(s) contents
 * ------- -------------------------------------------------------
 *  0-2 first instruction of bootstrap routine
 *  3-10 OEM name
 *  11-12 number of bytes per sector
 *  13 number of sectors per cluster
 *  14-15 number of reserved sectors
 *  16 number of copies of the file allocation table
 *  17-18 number of entries in root directory
 *  19-20 total number of sectors
 *  21 media descriptor byte
 *  22-23 number of sectors in each copy of file allocation table
 *  24-25 number of sectors per track
 *  26-27 number of sides
 *  28-29 number of hidden sectors
 *  30-509 bootstrap routine and partition information
 *  510 hexadecimal 55
 *  511 hexadecimal AA
 */
 
#ifndef BOOTSTRAP_SECTOR_H
#define BOOTSTRAP_SECTOR_H

typedef unsigned char BYTE; // BYTE is just an unsigned char, a single byte numeric value

struct BootStrapSector {
    BYTE firstInstruction[3];  // This is often a jump instruction to the boot sector code itself
    BYTE OEM[8];  		
    BYTE numBytesPerSector[2];
    BYTE numSectorsPerCluster[1];
    BYTE numReservedSectors[2];
    BYTE numCopiesFAT[1];
    BYTE numEntriesRootDir[2];
    BYTE numSectors[2];
    BYTE mediaDescriptor[1];
    BYTE numSectorsInFAT[2];
    BYTE numSectorsPerTrack[2];
    BYTE numSides[2];
    BYTE numHiddenSectors[2];
    BYTE bootcode[480]; // may include additional metadata
    BYTE signature[2];	// the last bytes of the boot sector are, by definition, 55 AA.  This is a sanity check.
};

#endif
```

`fopen` the image, `malloc` a `BootStrapSector` and `fread` into it. To turn one `BYTE` into an integer, cast it to `int`. For a two-byte value, shift the upper byte and add the lower byte:

```c
unsigned int result = (unsigned int)(sector.numSectorsInFAT[1] << 8) | (unsigned int)(sector.numSectorsInFAT[0]);
```

For a single byte, use `unsigned int result = (unsigned int)(sector.numSectorsInFAT[0]);`. Print an `unsigned int` with `%u`. To print a byte array such as the OEM name, copy it into a null-terminated string:

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * Copies the contents of a char array into a newly allocated, null-terminated char*.
 *
 * @param src The source character array.
 * @param size The number of characters in the source array to copy.
 * @return A pointer to the newly allocated, null-terminated character array.
 *         Returns NULL if memory allocation fails.
 */
char* copyToNullTerminatedCharPtr(const char src[], size_t size) {
    // Allocate memory for the characters plus a null terminator
    char* dest = (char*)malloc((size + 1) * sizeof(char));
    if (dest == NULL) {
        // Handle memory allocation failure
        fprintf(stderr, "Memory allocation failed\n");
        return NULL;
    }

    // Copy the characters from src to dest
    memcpy(dest, src, size);

    // Null-terminate the string
    dest[size] = '\0';

    return dest;
}
```

### Step 3: Find the Root Directory

The FAT follows the boot sector, and the root directory follows the FAT. This formula gives the byte offset of the root directory. Use it with `fseek` and `SEEK_SET`:

```c
unsigned int byte_offset_of_root_dir = (num_reserved_sectors + (num_copies_FAT * num_sectors_in_FAT)) * num_bytes_per_sector;
```

Then `fread` the directory entries one at a time into a structure with this layout. The boot sector tells you how many entries there are, so you know how many times to loop:

```c
/*
From https://web.archive.org/web/20250307200822/https://www.cs.drexel.edu/~johnsojr/2012-13/fall/cs370/resources/UnderstandingFAT12.pdf
Offset Length Description
0x00 8 Filename
0x08 3 Extension
0x0B 1 Bit field for attributes
0x0C 10 Reserved
0x16 2 Time (coded as Hour*2048+Min*32+Sec/2)
0x18 2 Date (coded as Year-1980)*512+Month*32+Day)
0x1A 2 Starting Cluster Number
0x1C 4 File size (in bytes)
*/
```

Some entries are empty. Skip an entry unless `dir->filename[0] >= 'A' && dir->filename[0] <= 'Z'`. Also skip deleted files for the listing. Printing them would be a nice extra.

Decoding the date and time takes bit shifts. This program prints both. In your code, make separate functions that each return a `char*` that you `malloc` and fill with `sprintf`:

```c
#include <stdio.h>
#include <stdint.h>

typedef unsigned char BYTE;

void decodeFATDateTimeFromCharArray(BYTE time[2], BYTE date[2]) {
    // Convert char arrays to uint16_t, assuming little-endian format
    uint16_t encodedTime = (uint16_t)((unsigned char)time[1] << 8 | (unsigned char)time[0]);
    uint16_t encodedDate = (uint16_t)((unsigned char)date[1] << 8 | (unsigned char)date[0]);

    // Decoding time
    uint8_t hour = encodedTime >> 11; // Shift right 11 bits to get the first 5 bits
    uint8_t minute = (encodedTime >> 5) & 0x3F; // Shift right 5 bits and mask to get the next 6 bits
    uint8_t second = (encodedTime & 0x1F) * 2; // Mask to get the last 5 bits and then multiply by 2

    // Decoding date
    uint16_t year = (encodedDate >> 9) + 1980; // Shift right 9 bits to get the first 7 bits then add 1980
    uint8_t month = (encodedDate >> 5) & 0x0F; // Shift right 5 bits and mask to get the next 4 bits
    uint8_t day = encodedDate & 0x1F; // Mask to get the last 5 bits

    // Print decoded date and time
    printf("Decoded Date: %d-%02d-%02d\n", year, month, day);
    printf("Decoded Time: %02d:%02d:%02d\n", hour, minute, second);
}

int main() {
    // Example usage with char arrays:
    BYTE exampleTime[2] = {0x6f, 0x70}; // 14:03:30 in encoded form
    BYTE exampleDate[2] = {0x2f, 0x50}; // 2020-01-15 in encoded form

    decodeFATDateTimeFromCharArray(exampleTime, exampleDate);

    return 0;
}
```

The file size is four little-endian bytes. Combine them like this:

```c
unsigned int fileSize = 0;
fileSize |= (unsigned int)sizeArray[0];   // Least significant byte
fileSize |= (unsigned int)sizeArray[1] << 8;
fileSize |= (unsigned int)sizeArray[2] << 16;
fileSize |= (unsigned int)sizeArray[3] << 24;  // Most significant byte
```

### Step 4: List the Files

Run your program on [samplefat.bin](../files/asmt-fat/samplefat.bin). It should print the same listing as this one, with 27 files:

```
% msdosdir samplefat.bin
 Volume name is DISK      2
 Volume Serial Number is 16E0-1E1F

ADDNAME  EX_        14,032 08-31-94  12:00a
AVEXTRA  TXT           399 02-28-94  10:19a
DNR      EX_        17,336 12-16-94   6:47p
EMSBFR   EX_         1,407 08-31-94  12:00a
HOSTS                  715 08-31-94   7:37p
IPCONFIG EX_         8,509 08-31-94  12:00a
LICENSE  TXT         2,925 03-28-95   5:23p
LMHOSTS                817 08-31-94   7:36p
NEMM     DO_         1,764 08-31-94  12:00a
NETBIND  COM         8,513 08-31-94  12:00a
NETWORKS               395 08-31-94   6:52p
NMTSR    EX_        12,434 08-31-94  12:00a
PING     EX_        47,277 08-31-94  12:00a
PROTOCOL               795 08-31-94   6:52p
SERVICES             5,973 05-08-95   2:34p
SOCKETS  EX_        27,497 09-01-94   1:22p
TCPDRV   DO_         2,810 08-31-94  12:00a
TCPTSR   EX_        48,433 08-31-94  12:00a
TCPUTILS INI           233 08-31-94  12:00a
TINYRFC  EX_        23,561 12-01-94   7:39p
UMB      CO_         2,353 08-31-94  12:00a
VBAPI    386         9,524 08-31-94  12:00a
VSOCKETS 386         9,535 08-31-94  12:00a
WINSOCK  DL_        25,236 01-23-95   3:21p
WIN_SOCK DL_        16,122 08-31-94  12:00a
WSAHDAPP EX_         3,271 08-31-94  12:00a
WSOCKETS DL_        15,862 08-31-94  12:00a
       27 file(s)        307,728 bytes
```

Check your work with `hexdump -C samplefat.bin | less`. Find the boot sector fields and confirm that 512 appears as the bytes `00 02`. That is little-endian, and seeing it first proves you understand byte order. You can also dump one directory entry with `hexdump -s OFFSET -n 32 -C samplefat.bin`, where `OFFSET` is the root directory offset plus 32 times the entry number.

You do not need subdirectories, because this image has none. But design so that a later version could add them. Write small helper functions: one to read 1, 2 or 12 bits at an offset in either byte order, one to print a file's line, and one to print the header lines.

### Using `hexdump` to Examine Directory Entries

To examine directory entries in a FAT12 file system using `hexdump`, you'll need to determine the location of the directory entry and then use `hexdump` to display the relevant data. Here are the steps:

**Step 1: Determine Directory Entry Location**

1. **Understand FAT12 Structure**: Familiarize yourself with the structure of a FAT12 file system. Directory entries are typically 32 bytes long and are located after reserved sectors, FATs, and the root directory.

2. **Calculate Offset**:
   - Find the starting position of the directory entry within the file system. This requires knowledge of the number of reserved sectors, the size of each FAT, and the number of root directory entries. These values are specified in the boot sector of the FAT12 file system.
   
   - Use the following formula to calculate the offset in bytes:
   
     ```
     Offset = (ReservedSectors + NumberOfFATs * FATSize + RootDirEntries * 32) + EntryNumber * 32
     ```

   - Replace the variables with the appropriate values from the boot sector:
     - `ReservedSectors`: Number of reserved sectors.
     - `NumberOfFATs`: Number of File Allocation Tables (usually 2).
     - `FATSize`: Size of each FAT in sectors.
     - `RootDirEntries`: Number of entries in the root directory.
     - `EntryNumber`: The index of the directory entry you want to access (0 for the first entry, 1 for the second, and so on).

**Step 2: Use `hexdump` to Display Directory Entry**

{:start="3"}
3. **Run `hexdump`**:
   - Open a terminal and use the `hexdump` command to display the directory entry data.
   - The `-s` option is used to skip to the calculated offset, and the `-n` option specifies the number of bytes to display (usually 32 for a full directory entry).

   ```
   hexdump -s Offset -n 32 -C YourFAT12Image.img
   ```

   Replace `Offset` with the calculated offset value and `YourFAT12Image.img` with the path to your FAT12 file image.

4. **Interpret the Output**:
   - The `hexdump` command will display the directory entry data in hexadecimal format, along with the corresponding ASCII representation.
   - Each byte or group of bytes in the output corresponds to a specific attribute or field of the directory entry.
   - Refer to the FAT12 specification to interpret the values correctly.

By following these steps, you can use `hexdump` to view and analyze directory entries in a FAT12 file system, allowing you to inspect file attributes, names, and other relevant information.

### Step 5: Follow the Cluster Chain

Everything after the listing depends on one skill. Start at a file's starting cluster number (from its directory entry) and follow the chain through the FAT until you reach the end-of-chain marker.

<span id="the-12-in-fat12"></span>
**The 12 in FAT12.** Each entry is 12 bits, or 1.5 bytes. Every three bytes hold two entries. If `UV`, `WX` and `YZ` are the hexadecimal values of three consecutive bytes, the two entries are `XUV` and `YZW`. In words:

1. The first byte holds the low 8 bits of the first entry.
2. The low 4 bits of the second byte are the high 4 bits of the first entry.
3. The high 4 bits of the second byte are the low 4 bits of the second entry.
4. The third byte holds the high 8 bits of the second entry.

Write a function that returns the entry for a cluster number.

**Work an example.** Suppose the boot sector says: 1 reserved sector, 2 FATs, 9 sectors per FAT, 224 root directory entries, 512 bytes per sector and 1 sector per cluster.

1. The reserved area takes 1 sector.
2. The FATs take `2 x 9 = 18` sectors.
3. The root directory takes `224 x 32 / 512 = 14` sectors.
4. The first data sector is `1 + 18 + 14 = 33`.
5. The data region starts at byte `33 x 512 = 16896`.

Cluster numbers start at 2, because FAT entries 0 and 1 are reserved. So the offset of cluster `N` is:

```
offset(N) = data_region_start + (N - 2) * sectors_per_cluster * bytes_per_sector
```

For `N = 5`: `(5 - 2) x 1 x 512 = 1536`, and `16896 + 1536 = 18432`. `fseek` there to read cluster 5.

To get the next cluster, look up the current one in the FAT. The value is either the next cluster number or an end-of-chain marker (`0xFF8` to `0xFFF` in FAT12). The loop is:

```
cluster = starting_cluster (from the directory entry)
while cluster is not an end-of-chain marker (< 0xFF8):
    read/inspect the data at offset(cluster)
    cluster = FAT_lookup(cluster)   # the 12-bit unpacked value
```

To check the number of clusters a file should occupy, divide the size by the bytes per cluster and round up. A 1300 byte file at 512 bytes per cluster needs `ceil(1300 / 512) = 3` clusters. The last one holds only `1300 - 2 x 512 = 276` bytes. That is why extraction cuts the last cluster short: write `filesize mod clustersize` bytes for it.

Before the capstone, add and test two helpers:

1. Given a cluster number, return its byte offset. Test it by dumping a known cluster with `hexdump`.
2. Given a cluster number, return the next one. Test it by printing a whole chain and checking that it ends at a marker.

### Capstone Task (Choose One)

Choose one of these. Say which in your README.

**Option A: Undelete.** DOS does not erase a deleted file. It changes the first byte of the directory entry's name to `0xE5` and zeroes the file's FAT entries. To recover a file:

1. Find the entries whose first name byte is `0xE5`. These are the ones [the listing skipped](#suggestions).
2. Read the starting cluster from the entry. It usually survives deletion.
3. The chain is gone, so assume the file was contiguous. Read the file size bytes from consecutive clusters starting there.
4. Write the bytes to a new file. Ask the user for a first letter for the name.

**Option B: fsck-Style Chain Verifier.** A file system checker tests that the structures agree with each other. For each file in the root directory:

1. Follow the cluster chain from the starting cluster to the end-of-chain marker.
2. Check that the number of clusters matches the file size.
3. Find cross-linked clusters (in two files' chains) and lost clusters (in use in the FAT but not reachable from any directory entry).
4. Print each file's chain and every problem you found.

**Option C: Defragmenter.** A fragmented file has clusters that are not consecutive, which slows reads. For each file:

1. Follow its chain and record the cluster numbers.
2. Call it fragmented if the numbers are not consecutive. For example, `5, 6, 9, 10` is fragmented and `5, 6, 7, 8` is not.
3. Report the number of jumps in each chain.
4. Optional and ambitious: rewrite the image so every file is contiguous, updating each starting cluster and the FAT.

### Extra Credit: Extract the Files

Loop over the directory entries, follow each chain and write the clusters to a file in your current folder. Give it the file's name. The output should look like this:

```
% msdosextr samplefat.bin
Extracting: 27 files
ADDNAME.EX_, AVEXTRA.TXT, DNR.EX_, EMSBFR.EX_, HOSTS, IPCONFIG.EX_,
LICENSE.TXT, LMHOSTS, NEMM.DO_, NETBIND.COM, NETWORKS, NMTSR.EX_,
PING.EX_, PROTOCOL, SERVICES, SOCKETS.EX_, TCPDRV.DO_, TCPTSR.EX_,
TCPUTILS.INI, TINYRFC.EX_, UMB.CO_, VBAPI.386, VSOCKETS.386,
WINSOCK.DL_, WIN_SOCK.DL_, WSAHDAPP.EX_, WSOCKETS.DL_.
```

```
% ls
ADDNAME.EX_   IPCONFIG.EX_  NETWORKS      SOCKETS.EX_   UMB.CO_       WSAHDAPP.EX_
AVEXTRA.TXT   LICENSE.TXT   NMTSR.EX_     TCPDRV.DO_    VBAPI.386     WSOCKETS.DL_
DNR.EX_       LMHOSTS       PING.EX_      TCPTSR.EX_    VSOCKETS.386  sample.flp
EMSBFR.EX_    NEMM.DO_      PROTOCOL      TCPUTILS.INI  WINSOCK.DL_
HOSTS         NETBIND.COM   SERVICES      TINYRFC.EX_   WIN_SOCK.DL_
%
```

<span id="suggestions"></span>
### Common Mistakes

- Forgetting that clusters start at 2. Leave out the `(N - 2)` and you read the wrong cluster.
- Swapping the 12-bit packing. Re-read [The 12 in FAT12](#the-12-in-fat12): the `UV WX YZ` rule.
- Missing the end-of-chain marker. Stop when the value is `0xFF8` or greater.
- Writing past the file size on the last cluster.
- Mixing up byte order when you join two bytes. Use `(high << 8) | low`.

### Makefile

Every target below must exist.

| Target | What it does |
| --- | --- |
| `make` | Compiles `msdosdir` and your capstone program with no errors. |
| `make run` | Builds if needed and runs `msdosdir` on the sample image. |
| `make test` | Builds if needed and runs the listing and your capstone on the sample image, printing pass or fail. |
| `make clean` | Removes executables, object files, extracted files and core dumps. |

## What to Turn In

Make one Canvas submission. You work on your own.

1. One zip file with these at the top level:
   - `main.c`, `BootStrapSector.h` and any other source and header files you wrote.
   - The source for your capstone option.
   - `Makefile` with the targets above.
   - `README` that says how to build and run, which option you chose, and what output to expect.
2. Use the exact names this page gives. Name everything else clearly and the same way throughout.
3. Do not include `samplefat.bin`. It is a course file. Your `make test` may assume it sits in the same folder.
4. Leave out compiled files, core dumps, editor and OS files (`.DS_Store`, `*.swp`), old copies and large data files. If you submit a GitHub repository, add a `.gitignore` for them.
5. For the first draft, submit your listing so far with your questions. For the final, add a note on what you changed after the feedback.

## How It Is Graded

The rubric at the bottom of this page has one row for each requirement above, then rows for turning it in on time, documenting it, including every file, leaving out extras, organization and naming. Read the Proficient column before you submit.

## Self-Check

- Your listing shows 27 files with the sizes, dates and times in the sample.
- Your cluster offset helper gives `18432` for cluster 5 with the example numbers above.
- Your chain walk for every file ends at an end-of-chain marker.
- Your capstone prints something you can check by hand for at least one file.
- `make clean` leaves only your source files.

## Glossary

- **Cluster:** the smallest unit of disk space a file occupies. A file is a chain of clusters.
- **FAT:** the File Allocation Table. It has one entry per cluster, holding the next cluster of a file or an end-of-chain marker. It is a linked list stored as an array.
- **End-of-chain marker:** a FAT value (`0xFF8` to `0xFFF` in FAT12) meaning the last cluster of a file.
- **Directory entry:** a 32-byte record with a file's name, attributes, starting cluster and size.
- **Little-endian:** the least significant byte comes first, which is why 512 appears as `00 02`.
- **Fragmentation:** a file's clusters are not consecutive on disk.
- **Cross-linked clusters:** one cluster claimed by two files' chains.
