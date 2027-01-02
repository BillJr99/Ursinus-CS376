---
layout: assignment
permalink: Projects/SyscallProcess
title: "CS376: Operating Systems - System Calls and Processes in the Linux Kernel"

info:
  coursenum: CS376
  purpose: "Add your own system calls to the Linux kernel and test them from user programs. You cross from user space into the kernel and work with its process records."
  points: 100
  goals:
    - To manipulate kernel data structures that manage tasks
    - To explore the permissions model used by the Linux operating system
    - To create system calls to expose functionality from the kernel to the user
    - To write user-space wrapper functions that invoke a system call by number using `syscall()`
    - To test kernel functionality with user test programs that call those wrapper functions

  contract:
    a:
      - "Complete the system call for tasks 5-6 (6 is an A+)"
      - "Complete the wrapper function and user test program for task 5-6 (6 is an A+)"
      - Complete the writeup as part of the README
    b:
      - Complete the wrapper functions and user test programs for tasks 1-2
      - Complete the system calls for tasks 3-4
      - Complete the wrapper functions and user test programs for tasks 3-4
    c:
      - Complete the system calls in tasks 1-2
    d:
      - Complete the tutorial system call

  rubric:
    - weight: 6
      description: "Tutorial syscall mygetpid builds, boots and prints the right pid"
      preemerging: "The tutorial syscall is not done."
      beginning: "The syscall is added, but it does not run."
      progressing: "The syscall works, but the pid matches only after a fix you note."
      proficient: "The tutorial syscall is registered, the kernel boots with it, and the test program prints a PID that matches ps."
    - weight: 10
      description: 'Task 1: steal sets uid and euid to 0 for a pid'
      preemerging: "steal is not implemented."
      beginning: "steal modifies the current task rather than the requested pid."
      progressing: "steal works for a running pid, but errors are not returned for a bad pid."
      proficient: "steal takes a pid_t, finds the task_struct by pid, sets uid and euid to 0, returns 0 on success and an error otherwise, and the test shows a new bash prompt as root."
    - weight: 10
      description: 'Task 2: quad quadruples the timeslice'
      preemerging: "quad is not implemented."
      beginning: "A timeslice is changed, but not quadrupled or not for the requested pid."
      progressing: "quad works, but the return value or the error case is wrong."
      proficient: "quad finds the task by pid, multiplies its timeslice by 4, returns the new timeslice, and a spin process shows the change; a bad pid returns an error."
    - weight: 10
      description: 'Task 3: swipe moves timeslice from a victim and its children'
      preemerging: "swipe is not implemented."
      beginning: "Some timeslice moves, but the amounts are wrong."
      progressing: "The victim's timeslice moves, but its children are not included or the check fails once."
      proficient: "swipe rejects target equal to victim, sets the victim and its children (except target) to 0, adds their timeslices to the target, and returns the amount taken."
    - weight: 9
      description: 'Task 4: zombify and the written explanation'
      preemerging: "zombify is not implemented."
      beginning: "zombify works, but the writeup is missing or generic."
      progressing: "zombify works and the writeup covers part of the explanation."
      proficient: "zombify sets exit_state to EXIT_ZOMBIE for the target, a top run shows the zombie, and the writeup explains what do_exit() does that zombify skips (such as the SIGCHLD to the parent) and why wait() still reaps it."
    - weight: 10
      description: 'Task 5: myjoin sleeps until the target exits'
      preemerging: "myjoin is not implemented."
      beginning: "The caller sleeps, but it is never woken, or it wakes immediately."
      progressing: "Joining works, but one error case or the wake-up is incomplete."
      proficient: "myjoin sets the caller TASK_INTERRUPTIBLE with sleep_on until the target exits, do_exit wakes the joiner, and errors for a missing, dead or zombie target are returned."
    - weight: 8
      description: 'Task 6: forcewrite ignores permissions, plus a paragraph on differences'
      preemerging: "forcewrite is not implemented."
      beginning: "The write works only for some files, or the paragraph is missing."
      progressing: "The write works, but the paragraph does not say why."
      proficient: "forcewrite writes to a read-only file by fd, based on sys_write, and the paragraph says exactly what you changed or omitted and why."
    - weight: 6
      description: "Wrapper library and a user test program for each syscall"
      preemerging: "No wrappers or tests are submitted."
      beginning: "Wrappers exist for half of the syscalls."
      progressing: "Every wrapper exists, but one test program is missing."
      proficient: "mysyscalls.c has a wrapper for every syscall (pid passed as long), and each has a test program that takes its input from the command line and shows the result."
    - weight: 3
      description: 'Makefile: make, make run, make test, make clean'
      preemerging: "No Makefile is submitted."
      beginning: "One or two targets work; the others are missing or fail."
      progressing: "Three of the four targets work as described."
      proficient: "All four targets work as the Makefile Requirements table says, and make test runs each test program and prints pass/fail output."
    - weight: 5
      description: "Submitted on time"
      preemerging: "Not submitted before it closes, 10 days after the due date."
      beginning: "Submitted two or more days late, before it closes. The 10% per day late penalty also applies."
      progressing: "Submitted up to one day late. The 10% late penalty also applies."
      proficient: "Submitted on or before the due date and time."
    - weight: 4
      description: "Submission logistics"
      preemerging: "Nothing usable reaches Canvas, or the submission cannot be opened."
      beginning: 'Several directions are not followed: for example the wrong file type, work split across repeated or separate submissions, or the kernel patch, the wrapper library, a test program, the Makefile or the writeup missing from the submission.'
      progressing: "One submission in the right place, with one small slip, such as a file that needs renaming or a link that does not open."
      proficient: "One Canvas submission in the format the assignment asks for (a patch of your kernel changes, mysyscalls.c and the test programs, the Makefile and the README or writeup); every file and link opens on the first try."
    - weight: 6
      description: "Documentation"
      preemerging: "No writeup or README, and almost no comments in the code."
      beginning: "The documentation is thin: it restates the code or leaves out how to build and run it."
      progressing: "The documentation covers the main parts and how to build and run, with one gap or unclear passage."
      proficient: "Complete and clear: a writeup that answers the zombify and forcewrite questions, says how to apply the patch, build and run each test, plus comments on each syscall. It explains what each part does and why."
    - weight: 4
      description: "All required files included"
      preemerging: "Half or more of the required items are missing or will not open."
      beginning: "One or two required items are missing or will not open."
      progressing: "Every required item is present, but one is incomplete, for example an empty section or an unfinished file."
      proficient: 'Every required item is present, complete and opens: the kernel patch, mysyscalls.c, a test program for each syscall, Makefile and writeup.'
    - weight: 3
      description: "Nothing extraneous"
      preemerging: 'The real files are buried in clutter: build output, compiled binaries, virtual environments, large data or old copies.'
      beginning: "Several unneeded items are included, such as object files, core dumps, editor or OS files (.DS_Store, *.swp) or duplicate copies."
      progressing: "One or two stray items are included, for example one compiled binary or a backup file."
      proficient: 'Only the required files are included: no build output, compiled files, core dumps, editor or OS files, duplicate or old copies, large data files, or secrets.'
    - weight: 3
      description: "Organization"
      preemerging: "Files are dumped without structure, or one file mixes unrelated work so a reader cannot find anything."
      beginning: 'A structure exists but is inconsistent: the syscalls is hard to follow, or indentation and formatting change from file to file.'
      progressing: "The layout is clear, with one inconsistency in order, indentation or file placement."
      proficient: "Each syscall has its own function in the kernel patch, wrapper and test program, in task order, with the Makefile and writeup at the top level; order, indentation and formatting are consistent, and a reader finds each part without asking."
    - weight: 3
      description: "Naming"
      preemerging: "Names the assignment specifies are ignored, and other names are cryptic or misleading (for example a.out, test1, x1, final2)."
      beginning: "Several names the assignment specifies are not used (the syscalls named steal, quad, swipe, zombify, myjoin and forcewrite exactly as the page spells them), or many other names are unclear, and some are cryptic single letters."
      progressing: "The names the assignment specifies are used, and other names are descriptive, with a few exceptions or one inconsistency."
      proficient: "The names the assignment specifies are used exactly (the syscalls named steal, quad, swipe, zombify, myjoin and forcewrite exactly as the page spells them); every other name is descriptive and follows one reasonable convention of your choosing, applied consistently, and any commits have meaningful messages."
  readings:
    - rlink: https://tldp.org/HOWTO/html_single/Implement-Sys-Call-Linux-2.6-i386/
      rtitle: "Implementing a System Call on Linux 2.6 for i386"
    - rlink: https://linuxgazette.net/133/saha.html
      rtitle: "Learning about Linux Processes by Amit Saha"
    - rlink: https://litux.nl/mirror/kerneldevelopment/0672327201/app01lev1sec4.html
      rtitle: "Traversing Linked Lists (in Linux)"
    - rlink: https://www.linuxjournal.com/article/5833
      rtitle: "Kernel Locking Techniques by Robert Love"

tags:
  - linux
  - kernel
  - project
  - syscall
  - processes

---

> **Core Concepts.** This project practices system calls, the user/kernel privilege boundary and process management in Linux. Each task crosses from user space into the kernel through the one door the kernel provides. The kernel structures you walk (the task list, and the `children` and `sibling` lists) are explained in the [Kernel Linked Lists, Locking, and File Data Structures](../KernelDataStructures) reference. Read it alongside Tasks 3 and 5.

## What to Do

Later projects have you change kernel data structures. Only the kernel can do that, so you will test with user programs. Normally a kernel exposes very little (Linux has only a couple hundred syscalls), but exposing more here keeps our projects simple. It is like calling `read()` or `write()`: you run kernel code, but only through its interface of system calls.

You build the project in layers. In the tutorial you add one syscall. Then you write six more. For each, you write a wrapper function that calls it and a user test program that calls the wrapper. Work alone. Plan on twelve to fifteen hours.

First, build and boot your custom kernel by following [Booting a Custom Linux Kernel](BootingCustomKernel). You cannot test a syscall until you run a kernel that has it.

### Tutorial: Creating a System Call

The examples come from Dr. Haungs of Cal Poly State University and [this article](https://tldp.org/HOWTO/html_single/Implement-Sys-Call-Linux-2.6-i386/) (32-bit example; file names differ).

1. Write the function in the kernel. Put it in an existing file such as `kernel/sched.c`, or in a new file that you add to the Makefile. This syscall returns the pid of the current process. To the user it is `mygetpid`, and in the kernel it is `sys_mygetpid`:

```c
asmlinkage long sys_mygetpid(void)
{
  return current->tgid;
}
```

{:start="2"}
2. Copy the prototype to `include/linux/syscalls.h`, near the bottom and before the `#endif`, so you can call it by name: `asmlinkage long sys_mygetpid(void);`
3. Register the call. On this 64-bit kernel the syscall table is generated from `include/asm-x86_64/unistd.h`, so the `__SYSCALL` entry in the next step also puts the call in the table; there is no separate table file to edit.
4. Syscalls have numbers. Edit `include/asm-x86_64/unistd.h` and add these lines at the end of the list, near line 633. In `vim`, type `633gg` to go there and `o` to start a new line. Your first number is `285`, because the last one in the list is `sys_eventfd` at `284`. Add one for each new syscall:

```c
#define __NR_mygetpid ^^^ //(where ^^^ is one more than the highest number in the list).
__SYSCALL(__NR_mygetpid, sys_mygetpid)
```

{:start="5"}
5. Build and install the kernel from inside the `linux-2.6.22.19` folder. If you work in the virtual machine, you must also `make install` and `update-grub`. Then reboot, and choose the kernel with your `EXTRAVERSION` in GRUB:

```
make -j2 EXTRAVERSION='.19-LASTNAME' C=0
su
make install
update-grub
reboot
```

{:start="6"}
6. Test it. Write a user program **outside the kernel source folder**, called `testSysCall.c`:

<!-- run: id=cs376-proj-syscallprocess-1 viz=c -->
```c
#include<stdio.h>
#include<unistd.h> /* Has mygetpid syscall number */

int main()
{
   int syscallnum = 285; // use your syscall number from earlier here
   printf("Process ID: %d\n", syscall(syscallnum)); // alternative to mygetpid() if this function is not exposed by the kernel to user-space
   return 0;
}
```
[Visualize this example](https://billjr99.github.io/Ursinus-CS376/viz/#cs376-proj-syscallprocess-1) <!-- code-viz link -->

Compile it with `gcc -I/The/location/of/your/kernel/include testSysCall.c`, for example `gcc -I/home/user/linux-2.6.22.19/include testSysCall.c`. That gives the program the kernel headers you edited. If you call the syscall by number, such as `syscall(285)`, you can leave out `-I`. Later, if your syscall has parameters, add them: `syscall(syscallnum, parameter1, parameter2)`.

It should print your process id, the same as `ps` shows for your shell. If it does, your whole build, register, boot and test loop works.

### Build a Wrapper Library

Real programs do not scatter `syscall(285)` through their code. The C library has wrapper functions, such as `getpid()`, `read()` and `write()`. Each forwards its arguments to `syscall()` under a friendly name. You build the same thing.

Create `mysyscalls.h` and `mysyscalls.c` in your home directory, outside the kernel source tree. Replace the numbers with the ones you assigned:

```c
/* mysyscalls.h */
#ifndef MYSYSCALLS_H
#define MYSYSCALLS_H
#include <sys/types.h>

long mygetpid(void);
long steal(pid_t pid);
long quad(pid_t pid);

#endif
```

```c
/* mysyscalls.c */
#include <unistd.h>
#include <sys/syscall.h>
#include "mysyscalls.h"

/* Replace the numbers below with the syscall numbers you assigned in unistd.h */
long mygetpid(void)      { return syscall(285); }
long steal(pid_t pid)    { return syscall(286, (long)pid); }
long quad(pid_t pid)     { return syscall(287, (long)pid); }
```

Your user test program now reads like ordinary C, because the syscall number is hidden in the wrapper. It includes `mysyscalls.h`, the header you created above; keep `mysyscalls.h` and `mysyscalls.c` beside this program. The compile line below builds the wrapper and the test together.

```c
#include <stdio.h>
#include <stdlib.h>
#include "mysyscalls.h"

int main(int argc, char *argv[]) {
    if (argc != 2) { fprintf(stderr, "Usage: %s <PID>\n", argv[0]); return -1; }
    long pid = atol(argv[1]);
    if (steal(pid) == 0) printf("Process %ld elevated to root.\n", pid);
    else                 perror("steal failed");
    return 0;
}
```

Build and run it by compiling the library with the test program:

```
gcc -o teststeal testSteal.c mysyscalls.c
./teststeal <your bash pid>
```

For each task below, add a wrapper to `mysyscalls.c` and `mysyscalls.h`, then write a small test program for it.

### Task 1: Elevate a Process to Root

Write a syscall `steal` that takes a `pid_t` and sets that process's `task_struct` `uid` and `euid` to `0`. That makes the process root. This is awful to do in reality. We do it so you feel the power of the kernel, and the care it takes.

Your test program takes a pid on the command line. Convert it with `long atol(char*)`, because the wrapper takes a `long`, not an `int`. Run it on your bash shell, then start a new bash. Your prompt should change from `$` to `#`. No password is needed. Use `ps` to find the pid of your shell. Return `0` on success and a token number on failure.

For reference, here is a test program that calls the syscall directly by number. Run it with `./a.out <your bash pid number>`:

```c
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/syscall.h>

#define EXIT_FAILURE -1
#define EXIT_SUCCESS 0

int main(int argc, char *argv[]) {
    // Check if the command line argument count is correct
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <PID>\n", argv[0]);
        exit(EXIT_FAILURE); // A token value for a failure condition
    }
    
    // Convert argv[1] to a long to represent the PID
    long pid = atol(argv[1]);
    
    // Check for conversion error
    if (pid <= 0) {
        fprintf(stderr, "Error: Invalid PID.\n");
        exit(EXIT_FAILURE);
    }
    
    // Attempt to invoke the syscall to elevate the process to root
    // Note: The syscall number is assumed to be 286 for demonstration purposes.
    // This syscall number and functionality are hypothetical and not part of standard Linux distributions.
    long result = syscall(286, pid);
    
    // Check the result of the syscall
    if (result == 0) {
        printf("Process %ld elevated to root successfully.\n", pid);
    } else {
        perror("Error elevating process to root");
        exit(EXIT_FAILURE);
    }
    
    return EXIT_SUCCESS;
}
```

To find a task by its pid, you cannot use `current`, because that is the calling process. Loop over the list of running tasks with this macro. [This article](https://linuxgazette.net/133/saha.html) describes the list:

```c
struct task_struct *task;
for_each_process(task)
{
    // if task->pid is equal to the pid you're searching for
    // then task is the task_struct you are seeking!
}
```

### Task 2: Quadruple a Timeslice

Write a syscall `quad` that takes a pid, finds its `task_struct`, and quadruples its timeslice. Return the new timeslice on success and a token number on failure.

Find the timeslice field in `include/linux/sched.h`. The `task_struct` starts on [line 821](https://elixir.bootlin.com/linux/v2.6.22.19/source/include/linux/sched.h#L821), and the field is on line 851.

To test, write a program `spin` whose `main` is `while(1);`. Run several in the background and get their pids from `ps`. You will not see much at first. Run `top` and watch the CPU time each `spin` uses change after the call.

### Task 3: Swipe a Timeslice

Write a syscall `swipe` that takes a `target` pid and a `victim` pid. If `target != victim`, set the victim's timeslice to 0 and add it to the target. Do the same for every child of the victim that is not the target. Return the timeslice taken on success and a token number on failure.

A `task_struct` has a `children` list, and the children are linked by their `sibling` fields. Walk it like this, adapted from [Linux Kernel Development by Robert Love](https://litux.nl/mirror/kerneldevelopment/0672327201/app01lev1sec4.html):

```c
struct list_head *p;
struct task_struct *child;

// assumes you already have a task_struct* victim defined
list_for_each(p, &(victim->children)) {
        child = list_entry(p, struct task_struct, sibling); // the next child is a sibling of this child, not the child of this child!
        // your code here
}
```

### Task 4: Turn a Process into a Zombie

Write a syscall `zombify` that takes a `target` pid and sets its `exit_state` (see line 869 of `include/linux/sched.h`) to `EXIT_ZOMBIE`. Run a program, call `zombify` on it, and watch it in `top`.

Then read [`do_exit()`](https://elixir.bootlin.com/linux/v2.6.22.19/source/kernel/exit.c#L862). It does more than set that state. `exit_notify()`, which it calls on line 842, sets `EXIT_ZOMBIE`. Answer in your writeup:

1. Why are the other steps in `do_exit()` needed in practice? What happens differently with your syscall?
2. `do_exit()` sends `SIGCHLD` to the parent through `exit_notify()`. Why does that matter? How does your version differ?
3. Even so, why is the process reaped when the parent calls `wait()`?

### Task 5: Thread Join

Write a syscall `myjoin` that takes a `target` pid and sleeps in `TASK_INTERRUPTIBLE` until that process exits. Use the `sleep_on` and `wake_up` family of calls. At most one process may join a given process.

`do_exit()` in `kernel/exit.c` runs when a process exits, so it can check whether anyone joined it. Keep that information in the `task_struct` in `sched.h`, and set the initial values in `do_fork()` in `kernel/fork.c`. In `do_fork()` the process is `p`, and in `do_exit()` it is `tsk`, not `current`.

Check for errors. The target must exist, and must not already be dead, a zombie or otherwise ended. Use [`lock_kernel()` and `unlock_kernel()`](https://www.linuxjournal.com/article/5833) so the target cannot finish during your call.

Here is the plan in pseudocode:

```
add a struct task_struct* joiner field to the task_struct, and add a line to do_fork() to set this field to null
add a wait_queue_head_t joinqueue to task_struct, and add a line to do_fork() to init_waitqueue_head(&(p->joinqueue)) after the call to `copy_process`, and specifically, inside the error check statement `if(!IS_ERR(p))`

in your join system call:
    lock_kernel()

    check if the target pid is null (unlock the kernel and return if it is)

    get the target pid task_struct

    check if the target->exit_state field is EXIT_ZOMBIE (unlock the kernel and return if so)

    check if target->joiner is not null (unlock the kernel and return if so)

    set target->joiner = current
    
    unlock_kernel()

    WHILE target->joiner == current 
        interruptible_sleep_on(&(target->joinqueue)) 
    
in do_exit:
    if tsk->joiner is not null, set it to null
    wake_up_interruptible_sync(&(tsk->joinqueue)); 
```

Test it with two programs. The first sleeps for 20 seconds and returns. The second joins to it, prints a log message and returns. The message must not appear until the first program ends, after about 20 seconds.

### Task 6: Forcewrite

Write a syscall `forcewrite` that takes an `int` file descriptor like `sys_write` does, and writes to the file, but ignores the file permissions. Use `sys_write` as a model, and copy from it freely. You may leave out some of its calls, or copy and change the subroutines it calls.

Test it by making a read-only file and writing to it anyway. Write a paragraph on how your `forcewrite` differs from the stock `sys_write`, what you changed exactly, and why.

For more on how Linux manages processes, read [Linux Kernel Process Management](https://web.archive.org/web/20250207152722/http://www.informit.com/articles/article.aspx?p=370047).

### Common Mistakes

- Missing one of the three places a syscall is registered: the function, `syscalls.h`, and `unistd.h` (whose `__SYSCALL` entry also builds the 64-bit table). A missing entry gives `-ENOSYS` at run time.
- Booting an old kernel. After `make install`, `update-grub` and `reboot`, choose the kernel with your `EXTRAVERSION` name in GRUB.
- Using `int` for the pid. `syscall()` passes `long`. Use `atol`, not `atoi`.
- Using a `task_struct` you never found. `for_each_process` can finish with no match, so check for `NULL`.
- Not locking in `myjoin`, so the target exits mid-call. See [kernel locking](../KernelDataStructures#part-2-kernel-locking).

### Makefile

Build the wrapper library and your test programs. Every target below must exist.

| Target | What it does |
| --- | --- |
| `make` | Compiles `mysyscalls.c` with each test program, with no errors. |
| `make run` | Builds if needed and runs a test program with a sample argument. |
| `make test` | Builds if needed and runs your test programs, printing pass or fail. |
| `make clean` | Removes executables, object files and core dumps. |

## What to Turn In

Make one Canvas submission. You work on your own.

1. One zip file with these at the top level:
   - One patch file of your kernel changes, made with `diff` or `git diff`. Do not include the whole kernel tree.
   - `mysyscalls.c` and its header, and one test program for each syscall: `steal`, `quad`, `swipe`, `zombify`, `myjoin` and `forcewrite`.
   - `Makefile` with the targets above.
   - `README` that says how to build and run, and what each test shows, with your answers to the Task 4 and Task 6 questions.
2. Use the exact names this page gives. Name everything else clearly and the same way throughout.
3. Leave out compiled files, core dumps, editor and OS files (`.DS_Store`, `*.swp`), old copies and large data files. If you submit a GitHub repository, add a `.gitignore` for them.
4. Do not include the kernel tree or the disk image.

## How It Is Graded

The rubric at the bottom of this page has one row for each task, then rows for turning it in on time, documenting it, including every file, leaving out extras, organization and naming. Read the Proficient column before you submit.

## Self-Check

- The tutorial syscall prints the same pid that `ps` shows.
- `steal` changes your shell's prompt from `$` to `#` in a new bash.
- `top` shows a `spin` process use more or less CPU after `quad` and `swipe`.
- `myjoin` holds the second program until the first one ends.
- `forcewrite` writes to a read-only file, and your paragraph says why the stock call does not.
- `make clean` leaves only your source files.

## Glossary

- **System call (syscall):** the controlled entry point through which user programs request kernel services.
- **Wrapper function:** a small user-space function that hides a syscall number behind a friendly name by calling `syscall()`.
- **User test program:** a user-space program that calls your wrappers to check a syscall.
- **`task_struct`:** the kernel's record for one process. Your syscalls find and change it.
- **`current`:** a kernel macro for the `task_struct` of the process that made the syscall.
- **Timeslice:** the CPU time the scheduler gives a task before it preempts it.
- **Zombie:** a process that has ended but has not yet been reaped by its parent.
