---
layout: assignment
permalink: Labs/MemoryDebugC
title: "CS376: Operating Systems - Debugging and Memory Management in C"

info:
  coursenum: CS376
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
      preemerging: "No README or writeup, and the code has almost no comments."
      beginning: 'The documentation is present but thin: it restates the code or leaves out how to build and run it (expected: a README or writeup that covers each part, includes the valgrind reports and commands you ran, answers the timing question, and explains the bug fixes, plus comments at the pointer-heavy code).'
      progressing: 'Documentation covers the main parts and how to build and run, with one gap or unclear passage (expected: a README or writeup that covers each part, includes the valgrind reports and commands you ran, answers the timing question, and explains the bug fixes, plus comments at the pointer-heavy code).'
      proficient: 'Complete and clear: a README or writeup that covers each part, includes the valgrind reports and commands you ran, answers the timing question, and explains the bug fixes, plus comments at the pointer-heavy code. It says what each part does and why, how to build and run, and what output to expect.'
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

> **Core Concepts - why this matters.** This lab reinforces the essential OS topics of *manual memory management*, *pointers and the process address space*, and *debugging systems code* with gdb and Valgrind. Every OS is written in C and lives or dies by correct pointer and memory handling - the leaks, overflows, and dangling pointers you hunt here are exactly the bugs that crash kernels. The linked-list work also previews the intrusive kernel lists in the [Kernel Data Structures reference](../KernelDataStructures).

## Part 1: C Programming and Pointer Arithmetic

1. Define an `int*` pointer variable, and create an array of 10 integers using `malloc()`.  Then, assign values to that array, print their values, and `free()` the integers.  Verify that your program does not leak memory by running it against `valgrind` (and include the report you get from `valgrind` in your submission).

2. Using `malloc()`, create a `char**` pointer that contains 10 `char*`'s, then in a loop, initialize each of the 10 `char*`'s to a `char` array of size 15, and initialize each to a word of your choice (don't forget the null terminator `\0`) -- and print them to screen.  Again, free all your `malloc`'s, and verify the result with `valgrind`.  Use `strcpy` to copy a string into a `char*`, or, to create more interesting strings, you can use `sprintf` like this: `sprintf(a[i], "%s %d", "Bill", i);` creates the string `Bill` with the counter `i` appended to it after a space.

3. Write a function `sort()` that takes in an `int* a` and `int size`, and sorts the array using pointer arithmetic.  That is, you should not use array notation `a[n]` to refer to elements in your array, but rather direct pointer addressing `*(a+n)`

4. Write another function to take in a linked list of `struct`s that you create (with an `int` data element, and a `struct ListNode*`), and sort the linked list. Note that you should swap the actual nodes and not just the values within those nodes.  More Details about the `swap` routine are given below.

### Swapping Linked List Nodes

Consider the following scenario using a doubly linked list (a linked list with both `prev` and `next` pointers so that you can point to both your previous and next neighbors).  If you turned this logic into a subroutine called, say, `swap`, then you could pass nodes `B` and `D` to this function and update the entire list.  

- The initial doubly linked List is: `A->B->C->D->E`, and we wish to swap nodes B and D.
    - A: next = B
    - B: prev = A, next = C
    - C: prev = B, next = D
    - D: prev = C, next = E
    - E: prev = D

- Update the neighbors of B and D:
    - A's next should point to D, since D will follow A after the swap (where B used to be)
    - E's prev should point to B, since B will come before E after the swap (where D used to be)
    - C's prev should point to D, since D will come before C after the swap (where B used to be)
    - C's next should point to B, since B will come after C after the swap (where D used to be)
    
- Update the pointers from B and D:
    - B's prev should become D's current prev, which is C
    - B's next should be D's current next, which is E
    - D's prev should beocme B's current prev, which is A
    - D's next should be B's current next, which is C
 
- The final list structure is: `A->D->C->B->E`, with the following pointers:
    - A: next = D
    - D: prev = A, next = C
    - C: prev = D, next = B
    - B: prev = C, next = E
    - E: prev = B 

Keep in mind, however, that in the general case, there may be some additional considerations, such as:

- Some of the neighbors of these nodes may be `NULL` (for example, if the node you are swapping is at the beginning or end of the list).  Any time you perform an operation that dereferences a pointer (that is, `*a`, `a->x`, or `a[i]`), make sure the pointer `a` is not `NULL` with an `if` statement.  Otherwise, you'll get a segmentation fault.
- The nodes being swapped may be adjacent (so the `next` and `prev` pointers are shared)
- The nodes being swapped do not share a common neighbor (`C` in this example)
    
You'll want to check for and test these boundary cases.  Draw yourself a diagram of this scenario, showing each step, and draw diagrams for the boundary cases to see how they differ.

### Linked List Node Swapping Implementation Strategy

The goal of our `swap` function is to interchange two nodes (`node1` and `node2`) within the list without altering the actual data contained within any node. This function needs to handle two primary scenarios:

1. Swapping adjacent nodes.
2. Swapping non-adjacent nodes.

Additionally, the function must correctly update the head of the list if either of the nodes being swapped is the first node in the list.

To do this, the prototype of your swap function will look like this, where `struct ListNode` is a doubly-linked list with `prev` and `next` pointers:

```c
void swap(struct ListNode **head, struct ListNode *node1, struct ListNode *node2);
```

`head` is passed as a `struct ListNode **` because it is a pointer to a `struct ListNode`, but itself must be passed as a pointer so that it can be dereferenced for assignment (i.e., `*head = something`).  

First, check if `*head` is equal to `node1` or `node2`.  If so, you'll want to set `*head` to the other node, since we're swapping with that node.  That way, the `head` will still point to the beginning of the list.

Next, check if the nodes are adjacent (by asking if `node1->next` is `node2` or vice-versa), and execute either the adjacent nodes algorithm or the non-adjacent nodes algorithm below depending on what you find.  

#### Adjacent Nodes

When `node1` and `node2` are adjacent, the function must carefully update the pointers to maintain the integrity of the list. This involves:

- Ensuring `node1` is always to the left of `node2` to simplify logic.
- Correctly updating the prev and next pointers of `node1`, `node2`, and their neighboring nodes.
- Updating the head pointer if `node1` was the head of the list at the start of the function (now it is `node2`); since we ensured that `node1` comes first in the adjacent scenario, we don't have to check `node2`.

To simplify our logic, let's ensure that `node1` points to `node2` in the case where they're adjacent.  if the nodes are adjacent and `node2` points to `node1`, perform a standard swap so that we always swap adjacent nodes left to right:

```c
struct ListNode* tmp;
tmp = node1;
node1 = node2;
node2 = tmp;
```

To update the pointers, let's assume `node1` and `node2` are the nodes to be swapped, and `node1` is directly before `node2` in the list. The pointers to be updated include `node1->prev`, `node1->next`, `node2->prev`, `node2->next`, and potentially the `head` of the list if `node1` is the first node.  Then:

- If `node1->prev` exists (meaning `node1` is not the head), set `node1->prev->next` to `node2` to link the previous node to `node2`.
- If `node2->next` exists, set `node2->next->prev` to node1 to ensure the node after `node2` now points back to `node1`.
- Set `node2->prev` to `node1->prev` to link `node2` to the previous node of `node1`.
- Set `node1->next` to `node2->next` to link `node1` to the next node of `node2`.
- Set `node1->prev` to `node2` and `node2->next` to `node1` to complete the swap by directly linking `node1` and `node2`.

#### Non-Adjacent Nodes

For non-adjacent nodes, the function performs a more generalized swap. It involves:

- Storing the prev and next pointers of both nodes to temporary variables.
- Updating the pointers of the nodes surrounding `node1` and `node2` to point to the correct nodes after the swap.
- Updating the head pointer if `node1` or `node2` was the head of the list at the start of the function (now it is the other node).  If `node1` was the head (`node1->prev` is NULL), update `head` to `node2`, and vice-versa for `node2`.

Updating the individual node pointers in the case of non-adjacent nodes, you have to deal with more pointers since the nodes are not directly linked to each other. You must update the pointers of `node1` and `node2`, as well as those of their previous and next nodes.

Make temporary variables to hold the original node neighbors, since we'll be changing them (but also revising these later):

- `temp1` stores `node1->prev`
- `temp2` stores `node1->next`
- `temp3` stores `node2->prev`
- `temp4` stores `node2->next`

Then, update `node1` as shown below, and also update `node2` in a similar way:

- If `node1->prev` is not NULL, set `node1->prev->next` to `node2` to link the previous node of `node1` to `node2`.
- Similarly, if `node1->next` exists, set `node1->next->prev` to `node2`.

Finally, update the immediate node neighbors to the temporaries we stored earlier:

- Set `node1->prev` to `temp3` (the original `prev` of `node2`).
- Set `node1->next` to `temp4` (the original `next` of `node2`).
- Set `node2->prev` to `temp1` (the original `prev` of `node1`).
- Set `node2->next` to `temp2` (the original `next` of `node1`).

#### Testing

Be sure to test your `swap` function with a linked list, by swapping adjacent nodes, non-adjacent nodes, the head of the list, and other test cases.  Do this **before** attempting to use it in your `sort` function.

## Part 2: Implementing the `ArrayList` Structure

I recommend creating a `struct` to represent your `ArrayList`, which contains a pointer to the array, the current size of the array (for example, large enough to hold 10 `int`s), and the number of elements currently stored in the array (initially `0`).

Write a program that, using `malloc()` and `realloc()`, creates an empty array of initial size `n=10`.  Write `add()`, `remove()` and `get()` functions for your structure which manipulate the array accordingly.  When adding beyond the end of the array, reallocate space such that the array contains one more element.  

### Reallocating the Array Size Dynamically

Note that the `add` function might call `realloc`, and if so, you'll update the parameter for your maximum array size.  For now, increase the maximum size by `1` every time you need to `realloc`.

#### Being Careful about Modifying Function Parameters

C uses pass-by-value semantics, so modifications to local parameters are made to local copies of those parameter values; they do not update the variable in the calling function.  So, if you are using a `struct` to represent your `ArrayList`, you can simply pass a pointer to that structure, and you can freely update the fields inside that `struct`.  You can, for example, set `myArrayList->array = realloc...` assuming `myArrayList` is a `struct ArrayList *`, and those changes will persist when your function returns.

However, if you pass the array directly, you'll need pass the array as an `int**` -- a pointer to the variable that contains the pointer to your array.  This way, you can modify the parameter as if it was passed by reference.  Although you can pass an `int *` array parameter to a function and make statements like `a[i] = 0;`, this is because this statement is equivalent to `*(a+i) = 0;`, which does indeed dereference the pointer to the address!  

A good rule of thumb is that if you ever have a statement like `x = something;` where `x` is a local parameter, you'll want to dereference it so that the modification persists beyond the function call.  That means passing a pointer to the parameter, even if the parameter itself is already a pointer.  So, if `x` is an `int`, pass an `int *`, and if `x` is an `int *`, pass an `int**`.  Then, update your statement to `*x = something;`.

### Experimenting with the Program's Performance

Time your program (using the command `time ./a.out ...`) for adding `100000` elements (or more).  

Then, modify the program such that it increases in size by a factor of `2` times the previous size.  Time it again.  What do you observe?

### Extra Credit (15%): Adding Items to and Removing Items from the Middle of an Array

It is fine to simply add and remove from the end of the array for this assignment.  If you are adding or removing to the middle of an array, you'll need to shift the remaining elements right or left to make room for the newly added element, or to remove the outgoing one.  The `memcpy` function can help you to shift the array elements around.  Consider the function prototype:

```c
#include <stdlib.h>
void *memmove(void *dest, const void *src, size_t size);
```

Be sure your `dest` address and `size` parameters reflect the size of the type you are moving.  That is, if you are moving an `int`, then you will want to multiply the offset shift amount by `sizeof(int)`.

To remove an item from the middle (say, from index `n`), you can shift the array starting at the address of `src[n]` to the left by 1.  You'll need to calculate these addresses like you did in Part 1, Problem 3 above.  You'll also need to calculate the `size` (the number of bytes to move): this is all the elements from position `n` to the end of the list, multiplied by `sizeof(int)`.  Similarly, to add an item to the middle, you could shift all the elements starting from address `src[n+1]` to the end of the array, to a destination address that is one `sizeof(int)` more than the source address.  As a hint, shifting to the right involves shifting to a destination address that is greater than the source address; shifting to the left is a shift to a destination address that is less than the source address.  Don't forget to update the number of elements in the array in both the `add` and `remove` cases, and be sure to resize the array if needed when adding.

## Part 3: Bug Hunt

For each example, run the program, and run it through the step debugger and valgrind to determine the bugs.  Provide the commands you ran and the reports you got, describe the problem, and fix the code!

### Step 1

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

### Step 2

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

### Step 3

```c
#include <stdio.h>

int main() {
    char *ptr = NULL; 
    printf("%c\n", *ptr); 
    return 0;
}
```

## Makefile Requirements

Include a `Makefile` with your submission supporting the following standard targets:

| Target       | What it must do                                                                     |
| ------------ | ----------------------------------------------------------------------------------- |
| `make`       | Compile all of your programs with `-g` (debug symbols) and no errors.               |
| `make run`   | Build if needed and run your primary program.                                        |
| `make test`  | Build if needed and run your programs under Valgrind (`valgrind --leak-check=full`), showing observable output. |
| `make clean` | Remove all executables, object files, and core dumps so a fresh `make` starts clean. |

## What to Turn In

Make one Canvas submission for this assignment. You work on your own unless the page says otherwise.

1. A single zip file (name it clearly), with the files below at one level (no extra enclosing folders):
   - All `.c` and `.h` files for Part 1, Part 2 and Part 3
   - `Makefile` with the targets in the Makefile Requirements table above
   - `README` (or writeup) with the commands you ran and what you found in the Bug Hunt
   - The valgrind reports
2. Where this page names a file, use that exact name. Otherwise name files clearly and use the same convention throughout.
3. Leave out build output and compiled files (object files, executables, core dumps), editor and OS files such as `.DS_Store` and `*.swp`, old copies, and large data files. If you submit a GitHub repository instead of a zip, add a `.gitignore` for these files.
