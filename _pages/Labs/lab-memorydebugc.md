---
layout: assignment
permalink: Labs/MemoryDebugC
title: "CS376: Operating Systems - Debugging and Memory Management in C"

info:
  coursenum: CS376
  purpose: "Practice C pointers and manual memory management, then find memory bugs with gdb and Valgrind. Every operating system is written in C and depends on this."
  points: 100
  goals:
    - Apply dynamic memory allocation for primitive data types using malloc()
    - Manage memory for arrays of strings
    - Apply pointer arithmetic to implement and reinforce sorting algorithms
    - Manipulate linked lists using their underlying memory structures
    - Demonstrate the underlying memory implementation of dynamic array structures
    - Demonstrate that arrays cannot grow on their own because they are fixed in memory

  rubric:
    - weight: 6
      description: 'Part 1.1: malloc an int array, fill, print, free; valgrind report'
      preemerging: "The task is not attempted."
      beginning: "The array is used, but it is not freed or printed."
      progressing: "The program is correct, but the valgrind report is missing or shows a leak."
      proficient: "An array of 10 ints is malloc'ed, filled, printed and freed, and the valgrind report shows no leaks and is included in the submission."
    - weight: 7
      description: 'Part 1.2: char** with 10 strings of 15 chars; strcpy, print, free'
      preemerging: "The task is not attempted."
      beginning: "The strings are printed, but the array is not built as asked, or memory leaks."
      progressing: "The strings work, but the report is missing or one buffer is not freed."
      proficient: "Ten char* each point to a 15-character buffer holding a null-terminated word, all printed and all freed, with a clean valgrind report included."
    - weight: 7
      description: 'Part 1.3: sort() using pointer arithmetic only'
      preemerging: "No sort is implemented."
      beginning: "The sort works for some arrays, or it mostly uses array notation."
      progressing: "The array sorts correctly, but array notation appears in one place."
      proficient: "sort takes an int pointer and size, sorts the array correctly, and reads and writes elements with *(a+n), never a[n]."
    - weight: 8
      description: 'Part 1.4: sort a linked list by swapping nodes'
      preemerging: "No list sort is implemented."
      beginning: "Values are swapped instead of nodes, or the sort fails on some lists."
      progressing: "The list sorts, but one case (head or last node) fails."
      proficient: "A list of structs with an int and a ListNode pointer is sorted by moving nodes (not copying values) and the head is updated when it moves."
    - weight: 12
      description: 'swap(): adjacent and non-adjacent nodes, head and NULL neighbors'
      preemerging: "swap is not implemented."
      beginning: "swap works only for one case, or leaves a broken list in others."
      progressing: "swap works for adjacent and non-adjacent middle nodes, with the head or tail case failing."
      proficient: "swap takes the head by pointer and updates every prev and next pointer correctly for adjacent nodes, non-adjacent nodes, the head, the tail and NULL neighbors, and your tests show each case."
    - weight: 12
      description: 'Part 2: ArrayList struct with add, remove and get using malloc and realloc'
      preemerging: "The ArrayList is not implemented."
      beginning: "Add and get work, but growth beyond 10 or remove fails."
      progressing: "The functions work, but growth or a parameter update is wrong in one case."
      proficient: "A struct holds the array, its capacity (starting at 10) and its count; add grows the array with realloc and persists the change, remove and get work, and the struct is passed by pointer."
    - weight: 7
      description: 'Part 2: timing experiment, grow by 1 versus doubling'
      preemerging: "No timing is reported."
      beginning: "Only one strategy is timed."
      progressing: "Both are timed and reported, but the explanation is thin or unsupported."
      proficient: "Both growth strategies are timed with time for 100000 or more adds, the times are given, and the writeup explains what you observed and why."
    - weight: 9
      description: 'Part 3: bug hunt, three programs diagnosed and fixed'
      preemerging: "One or no bug is addressed."
      beginning: "Two bugs are found and fixed with evidence."
      progressing: "Three bugs are fixed, but evidence or explanation is missing for one."
      proficient: "For each of the three programs you give the commands you ran (debugger and valgrind), the report, a description of the bug, and the fixed code."
    - weight: 4
      description: 'Makefile: make with -g, make run, make test under valgrind, make clean'
      preemerging: "No Makefile is submitted."
      beginning: "One or two targets work; the others are missing or fail."
      progressing: "Three of the four targets work as described."
      proficient: "All four targets work as the Makefile Requirements table says, and make test runs the programs under valgrind --leak-check=full and compiles with -g."
    - weight: 5
      description: "Submitted on time"
      preemerging: "Submitted after the deliverable closed (more than 10 days late, or in finals week), or never submitted."
      beginning: "Submitted 4 to 10 days after the due date, so the late penalty of 10% per day is 40% or more."
      progressing: "Submitted 1 to 3 days after the due date, so a late penalty of 10% to 30% applies."
      proficient: "Submitted on or before the due date and time, with no late penalty."
    - weight: 4
      description: "Submission logistics"
      preemerging: "Nothing usable reaches Canvas, or the submission cannot be opened."
      beginning: 'Several directions are not followed: for example the wrong file type, work split across repeated or separate submissions, or a source file, the Makefile, a valgrind report or the writeup missing from the submission.'
      progressing: "One submission in the right place, with one small slip, such as a file that needs renaming or a link that does not open."
      proficient: "One Canvas submission in the format the assignment asks for (a zip with all .c and .h files, the Makefile, the README or writeup and the valgrind reports); every file and link opens on the first try."
    - weight: 6
      description: "Documentation"
      preemerging: "No README or writeup, and almost no comments in the code."
      beginning: "The documentation is thin: it restates the code or leaves out how to build and run it."
      progressing: "The documentation covers the main parts and how to build and run, with one gap or unclear passage."
      proficient: "Complete and clear: a README or writeup that covers each part, includes the valgrind reports and commands you ran, answers the timing question, and explains the bug fixes, plus comments at the pointer-heavy code. It explains what each part does and why."
    - weight: 4
      description: "All required files included"
      preemerging: "Half or more of the required items are missing or will not open."
      beginning: "One or two required items are missing or will not open."
      progressing: "Every required item is present, but one is incomplete, for example an empty section or an unfinished file."
      proficient: 'Every required item is present, complete and opens: the Part 1, Part 2 and Part 3 programs, Makefile, writeup and valgrind reports.'
    - weight: 3
      description: "Nothing extraneous"
      preemerging: 'The real files are buried in clutter: build output, compiled binaries, virtual environments, large data or old copies.'
      beginning: "Several unneeded items are included, such as object files, core dumps, editor or OS files (.DS_Store, *.swp) or duplicate copies."
      progressing: "One or two stray items are included, for example one compiled binary or a backup file."
      proficient: 'Only the required files are included: no build output, compiled files, core dumps, editor or OS files, duplicate or old copies, large data files, or secrets.'
    - weight: 3
      description: "Organization"
      preemerging: "Files are dumped without structure, or one file mixes unrelated work so a reader cannot find anything."
      beginning: 'A structure exists but is inconsistent: the parts is hard to follow, or indentation and formatting change from file to file.'
      progressing: "The layout is clear, with one inconsistency in order, indentation or file placement."
      proficient: "Each part has its own clearly named file or folder, with the writeup, reports and Makefile at the top level; order, indentation and formatting are consistent, and a reader finds each part without asking."
    - weight: 3
      description: "Naming"
      preemerging: "Names the assignment specifies are ignored, and other names are cryptic or misleading (for example a.out, test1, x1, final2)."
      beginning: "Several names the assignment specifies are not used (functions named sort and swap as the page says, an ArrayList struct with add, remove and get, and clear variable names), or many other names are unclear, and some are cryptic single letters."
      progressing: "The names the assignment specifies are used, and other names are descriptive, with a few exceptions or one inconsistency."
      proficient: "The names the assignment specifies are used exactly (functions named sort and swap as the page says, an ArrayList struct with add, remove and get, and clear variable names); every other name is descriptive and follows one reasonable convention of your choosing, applied consistently, and any commits have meaningful messages."
      
  readings:  
    - rlink: "https://web.archive.org/web/20260213233031/http://www.tutorialspoint.com/cprogramming/index.htm"
      rtitle: C Programming Tutorial
    - rlink: ../GDBValgrind
      rtitle: "Helpful Debugging Tools: GDB and Valgrind"
    - rlink: ../UbuntuDocker
      rtitle: "Launching an Ubuntu virtual machine with Docker"      
    - rlink: https://valgrind.org/docs/manual/quick-start.html
      rtitle: Valgrind
    - rlink: https://www.geeksforgeeks.org/gdb-step-by-step-introduction/
      rtitle: GDB Step by Step Introduction

tags:
  - c
  - pointers

---

> **Core Concepts.** Operating systems are written in C and depend on correct pointer and memory handling. The leaks, overflows and dangling pointers you hunt here are the bugs that crash kernels. The linked-list work also previews the intrusive kernel lists in the [Kernel Data Structures reference](../KernelDataStructures). For the tools, see [GDB and Valgrind](../GDBValgrind).

## What to Do

You write four small C programs in Part 1, an `ArrayList` in Part 2, and debug three broken programs in Part 3. Work alone. Plan on eight to ten hours. Do the parts in order, and run Valgrind after each program.

### Part 1: C Programming and Pointer Arithmetic

1. Define an `int*` and use `malloc()` to make an array of 10 integers. Assign values, print them and `free()` them. Run `valgrind` and include its report.
2. Use `malloc()` to make a `char**` that holds 10 `char*` pointers. In a loop, point each at a `char` array of size 15 and fill it with a word of your choice. Remember the null terminator `\0`. Print the words, `free` everything, and check with `valgrind`. To build strings such as `Bill 3`, use `sprintf(a[i], "%s %d", "Bill", i);`.
3. Write `sort()`, which takes an `int* a` and an `int size` and sorts the array. Use pointer arithmetic, `*(a+n)`, and no array notation `a[n]`.
4. Make a doubly linked list of structures with an `int` and `prev` and `next` pointers, named `struct ListNode`. Write a function that sorts it by swapping the nodes themselves, not the values inside them. The swap is described below. Test it by itself before you use it in the sort.

#### How Swapping Nodes Works

Take the list `A->B->C->D->E`, and swap B and D to get `A->D->C->B->E`. Draw it. These pointers change:

- A's `next` becomes D. E's `prev` becomes B.
- C's `prev` becomes D, and C's `next` becomes B.
- B's `prev` becomes D's old `prev` (C), and B's `next` becomes D's old `next` (E).
- D's `prev` becomes B's old `prev` (A), and D's `next` becomes B's old `next` (C).

Check for these special cases, and draw a diagram of each:

- A neighbor is `NULL` because a node is at the start or end of the list. Test every pointer for `NULL` before you use `*a`, `a->x` or `a[i]`, or you will get a segmentation fault.
- The two nodes are adjacent, so they share pointers.
- The two nodes do not share a neighbor like C above.

The prototype is below. `head` is a `struct ListNode **` so that you can assign `*head = something`:

```c
void swap(struct ListNode **head, struct ListNode *node1, struct ListNode *node2);
```

1. If `*head` is `node1` or `node2`, set `*head` to the other one, so `head` still points at the start of the list.
2. Check whether the nodes are adjacent, and use the matching case below.

**Adjacent nodes.** Make sure `node1` is the left one. If `node2` points to `node1`, interchange them first:

```c
struct ListNode* tmp;
tmp = node1;
node1 = node2;
node2 = tmp;
```

With `node1` directly before `node2`:

1. If `node1->prev` exists, set `node1->prev->next` to `node2`.
2. If `node2->next` exists, set `node2->next->prev` to `node1`.
3. Set `node2->prev` to `node1->prev`.
4. Set `node1->next` to `node2->next`.
5. Set `node1->prev` to `node2`, and `node2->next` to `node1`.

**Non-adjacent nodes.** Save the neighbors first, since you are about to change them:

- `temp1` is `node1->prev`, `temp2` is `node1->next`, `temp3` is `node2->prev` and `temp4` is `node2->next`.

Then:

1. If `node1->prev` exists, set `node1->prev->next` to `node2`. If `node1->next` exists, set `node1->next->prev` to `node2`.
2. Do the same for `node2`'s neighbors, pointing them at `node1`.
3. Set `node1->prev` to `temp3` and `node1->next` to `temp4`.
4. Set `node2->prev` to `temp1` and `node2->next` to `temp2`.

Test the swap on adjacent nodes, non-adjacent nodes and the head of the list before you use it in `sort`.

### Part 2: The `ArrayList`

Make a `struct` for your `ArrayList` with three fields: a pointer to the array, the allocated size (start at 10 `int`s) and the number of elements stored (start at 0).

1. Use `malloc()` and `realloc()` to make an empty array of size 10. Write `add()`, `remove()` and `get()` for it.
2. When `add` runs past the end, `realloc` so there is room for one more element, and update the stored size.
3. Time adding 100000 elements (or more) with `time ./a.out`.
4. Change the program to double the size each time it needs more room. Time it again and write down what you see.

C passes arguments by value, so changing a local parameter does not change the caller's variable. If you pass a pointer to your `struct`, you can set `myArrayList->array = realloc(...)` and the change lasts. If you pass the array itself and want to change where it points, pass an `int**` and assign through it, `*x = something;`. A rule of thumb: to change a parameter of type `T`, pass a `T *`.

**Extra credit (15%): add and remove in the middle.** Shift the elements that follow to make room or close the gap. `memmove` is safe for overlapping memory:

```c
#include <stdlib.h>
void *memmove(void *dest, const void *src, size_t size);
```

Multiply the shift by `sizeof(int)`. To remove at index `n`, move the elements after `n` one place left. The number of bytes is the count of elements from `n` to the end times `sizeof(int)`. To add at `n`, move them one place right, and resize first if needed. Update the element count in both cases.

### Part 3: Bug Hunt

For each program, run it, then run it under a debugger and under `valgrind`. Report the commands you ran and what they showed, describe the bug and fix it.

#### Bug 1

<!-- run: id=cs376-lab-memorydebugc-1 viz=c -->
```c
#include <stdio.h>

int main() {
    char buffer[10];
    for (int i = 0; i <= 10; i++) {
        buffer[i] = 'a'; 
    }
    printf("Buffer: %s\n", buffer);
    return 0;
}
```
[Visualize this example](https://billjr99.github.io/Ursinus-CS376/viz/#cs376-lab-memorydebugc-1) <!-- code-viz link -->

#### Bug 2

<!-- run: id=cs376-lab-memorydebugc-2 viz=c -->
```c
#include <stdio.h>
#include <string.h>

int main() {
    char src[] = "hello";
    char dest[5]; 
    strcpy(dest, src); 
    printf("Dest: %s\n", dest);
    return 0;
}
```
[Visualize this example](https://billjr99.github.io/Ursinus-CS376/viz/#cs376-lab-memorydebugc-2) <!-- code-viz link -->

#### Bug 3

```c
#include <stdio.h>

int main() {
    char *ptr = NULL; 
    printf("%c\n", *ptr); 
    return 0;
}
```

### Makefile

Every target below must exist.

| Target | What it does |
| --- | --- |
| `make` | Compiles all programs with `-g` and no errors. |
| `make run` | Builds if needed and runs your main program. |
| `make test` | Builds if needed and runs your programs under `valgrind --leak-check=full`. |
| `make clean` | Removes executables, object files and core dumps. |

## What to Turn In

Make one Canvas submission. You work on your own.

1. One zip file with these at the top level:
   - All `.c` and `.h` files for Parts 1, 2 and 3.
   - `Makefile` with the targets above.
   - `README` with the commands you ran and what you found in the Bug Hunt.
   - The `valgrind` reports.
2. Use the exact names this page gives. Name everything else clearly and the same way throughout.
3. Leave out compiled files, core dumps, editor and OS files (`.DS_Store`, `*.swp`), old copies and large data files. If you submit a GitHub repository, add a `.gitignore` for them.

## How It Is Graded

The rubric at the bottom of this page has one row for each program and each Bug Hunt step, then rows for turning it in on time, documenting it, including every file, leaving out extras, organization and naming. Read the Proficient column before you submit.

## Self-Check

- Every Part 1 and Part 2 program shows no leaks and no errors under `valgrind --leak-check=full`.
- Your sort works on a list of one node, two nodes, and a list in reverse order.
- Your doubling version of Part 2 is much faster than the grow-by-one version.
- In each bug, you can name the line that is wrong and what `valgrind` said about it.
- `make clean` leaves only your source files.
