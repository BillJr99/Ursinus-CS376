---
layout: assignment
permalink: Labs/Volatile
title: "CS376: Operating Systems - Volatile Variables and Thread Visibility"

info:
  coursenum: CS376
  purpose: "Start from a deliberately broken threaded program, watch it lose updates, and fix it with a mutex. You learn why volatile does not make a program thread-safe."
  points: 100
  goals:
    - Diagnose a concurrency bug by starting from non-working code and observing its failure
    - Distinguish visibility, atomicity, and instruction reordering as three separate problems
    - Explain what the volatile keyword does and, crucially, what it does not do
    - Apply mutex locks to achieve correct synchronization where volatile alone fails

  rubric:
    - weight: 10
      description: 'Pass 1: broken program built and run 10 times with a results table'
      preemerging: "The broken program is not run."
      beginning: "A few counts are mentioned, without a table."
      progressing: "The table is present, but with fewer than 10 runs or no expected column."
      proficient: "The broken counter program is built with -pthread and run 10 times, and a table lists each run's final count next to the expected 2000000."
    - weight: 8
      description: 'Pass 1: helgrind report showing the race on counter'
      preemerging: "No helgrind report is given."
      beginning: "The report is mentioned, but not included."
      progressing: "The report is included, but it is not tied to the line or the cause."
      proficient: "The helgrind output with the command you ran is in the writeup and your sentence names the line that races."
    - weight: 8
      description: 'Pass 2: volatile version run 10 times with results'
      preemerging: "Pass 2 is not done."
      beginning: "The volatile change is made, but results are not recorded."
      progressing: "The runs are given, but with fewer than 10 or no comparison to Pass 1."
      proficient: "The counter is made volatile, the program is run 10 more times, and a table shows the count is still wrong and still varies."
    - weight: 14
      description: "Explaining visibility, atomicity and reordering"
      preemerging: "No explanation is given."
      beginning: "volatile is said to fail, but the reasons are vague or mix up the three problems."
      progressing: "Two of the three problems are explained correctly, and the cause is identified."
      proficient: "The writeup states why volatile did not fix the count, explains the three problems separately (visibility, atomicity, reordering), and names the lost-update failure as an atomicity problem."
    - weight: 14
      description: 'Pass 3: mutex solution prints 2000000 every run'
      preemerging: "No mutex solution is submitted."
      beginning: "A mutex is used, but runs still give wrong counts sometimes."
      progressing: "The result is right, but the mutex is not destroyed or created with init."
      proficient: "A pthread_mutex_t created with pthread_mutex_init and destroyed with pthread_mutex_destroy protects the increment, and ten runs all print 2000000."
    - weight: 6
      description: 'Pass 3: helgrind clean on the mutex version'
      preemerging: "No report is included."
      beginning: "The report is mentioned only."
      progressing: "The report is included but still shows a warning that you do not explain."
      proficient: "The helgrind report for the mutex version shows no race and is included with its command."
    - weight: 8
      description: "Reflection questions answered in the README"
      preemerging: "The questions are not answered."
      beginning: "Two are answered, or the answers are one sentence each."
      progressing: "All three are answered, with one lacking a reason or timing."
      proficient: 'All three questions are answered: why the mutex works (atomicity versus visibility), where the slowdown comes from with timings from time, and whether volatile is still needed.'
    - weight: 4
      description: 'Makefile: make, make run, make test, make clean'
      preemerging: "No Makefile is submitted."
      beginning: "One or two targets work; the others are missing or fail."
      progressing: "Three of the four targets work as described."
      proficient: "All four targets work as the Makefile Requirements table says, and make test builds and runs the broken, volatile and mutex versions and prints their counts."
    - weight: 5
      description: "Submitted on time"
      preemerging: "Submitted after the deliverable closed (more than 10 days late, or in finals week), or never submitted."
      beginning: "Submitted 4 to 10 days after the due date, so the late penalty of 10% per day is 40% or more."
      progressing: "Submitted 1 to 3 days after the due date, so a late penalty of 10% to 30% applies."
      proficient: "Submitted on or before the due date and time, with no late penalty."
    - weight: 4
      description: "Submission logistics"
      preemerging: "Nothing usable reaches Canvas, or the submission cannot be opened."
      beginning: 'Several directions are not followed: for example the wrong file type, work split across repeated or separate submissions, or a program version, the Makefile, the helgrind reports or the README missing from the submission.'
      progressing: "One submission in the right place, with one small slip, such as a file that needs renaming or a link that does not open."
      proficient: "One Canvas submission in the format the assignment asks for (a zip with the three .c versions, the Makefile, and the README with your tables, helgrind reports and answers); every file and link opens on the first try."
    - weight: 6
      description: "Documentation"
      preemerging: "No README, and almost no comments in the code."
      beginning: "The documentation is thin: it restates the code or leaves out how to build and run it."
      progressing: "The documentation covers the main parts and how to build and run, with one gap or unclear passage."
      proficient: "Complete and clear: a README with the tables, helgrind commands and reports, and answers to the reflection questions, plus comments on each version saying what changed. It explains what each part does and why."
    - weight: 4
      description: "All required files included"
      preemerging: "Half or more of the required items are missing or will not open."
      beginning: "One or two required items are missing or will not open."
      progressing: "Every required item is present, but one is incomplete, for example an empty section or an unfinished file."
      proficient: 'Every required item is present, complete and opens: the broken, volatile and mutex programs, Makefile, README and helgrind reports.'
    - weight: 3
      description: "Nothing extraneous"
      preemerging: 'The real files are buried in clutter: build output, compiled binaries, virtual environments, large data or old copies.'
      beginning: "Several unneeded items are included, such as object files, core dumps, editor or OS files (.DS_Store, *.swp) or duplicate copies."
      progressing: "One or two stray items are included, for example one compiled binary or a backup file."
      proficient: 'Only the required files are included: no build output, compiled files, core dumps, editor or OS files, duplicate or old copies, large data files, or secrets.'
    - weight: 3
      description: "Organization"
      preemerging: "Files are dumped without structure, or one file mixes unrelated work so a reader cannot find anything."
      beginning: 'A structure exists but is inconsistent: the three versions is hard to follow, or indentation and formatting change from file to file.'
      progressing: "The layout is clear, with one inconsistency in order, indentation or file placement."
      proficient: "Each pass has its own clearly named source file, and the README follows the order of the passes; order, indentation and formatting are consistent, and a reader finds each part without asking."
    - weight: 3
      description: "Naming"
      preemerging: "Names are cryptic or misleading (for example a.out, test1, x1, final2), with no convention you can follow."
      beginning: "Many names are unclear, or the convention changes from file to file, and some are cryptic single letters."
      progressing: "Names are descriptive and mostly consistent, with a few exceptions."
      proficient: "Any names the assignment specifies are used exactly; every other name is descriptive and follows one reasonable convention of your choosing, applied consistently, and any commits have meaningful messages."

  readings:
    - rlink: https://computing.llnl.gov/tutorials/pthreads/
      rtitle: "POSIX Threads Programming (LLNL)"
    - rlink: https://valgrind.org/docs/manual/hg-manual.html
      rtitle: "Helgrind: a thread error detector"
    - rlink: ../GDBValgrind
      rtitle: "Helpful Debugging Tools: GDB and Valgrind"

tags:
  - concurrent
  - c
  - threads

---

> **Core Concepts.** This lab builds the concurrency ideas behind the [Threaded Programming assignment](../Assignments/Threads): shared memory, synchronization and the memory model. You start from a program that is broken on purpose, watch it fail, guess why, and fix it. Along the way you learn that `volatile` is not a synchronization tool.

## What to Do

Two threads share one counter. Each adds 1 to it a million times, so it should end at 2000000. It almost never will. This lab is optional. Work alone. Plan on two hours. You make three passes over one small program.

1. **Pass 1:** observe the bug in a plain shared counter.
2. **Pass 2:** try `volatile`, and see that it does not fix the count.
3. **Pass 3:** fix it with a mutex, and explain why that was the missing piece.

### Pass 1: Observe the Bug

Create `counter.c` exactly as written. Do not fix it yet.

<!-- run: id=cs376-lab-volatile-1 viz=plain -->
```c
/* counter.c -- BROKEN ON PURPOSE. Do not fix yet; run it and observe. */
#include <stdio.h>
#include <pthread.h>

#define ITERATIONS 1000000

int counter = 0;   /* shared between both threads */

void* increment(void* arg) {
    for (int i = 0; i < ITERATIONS; i++) {
        counter = counter + 1;   /* the dangerous line */
    }
    return NULL;
}

int main() {
    pthread_t t1, t2;
    pthread_create(&t1, NULL, increment, NULL);
    pthread_create(&t2, NULL, increment, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    printf("Final count: %d (expected %d)\n", counter, 2 * ITERATIONS);
    return 0;
}
```
[Visualize this example](https://billjr99.github.io/Ursinus-CS376/viz/#cs376-lab-volatile-1) <!-- code-viz link -->

Compile with threading on, and run it several times:

```
gcc -pthread -o counter counter.c
./counter
```

The "Final count" should be less than 2000000 and different from run to run. If you get 2000000 once, run it again. The bug comes and goes.

Run it ten times and record each result in a table like this one. Your numbers will differ. That is the point.

| Run | Final count | Expected |
| --- | --- | --- |
| 1 | 1421885 | 2000000 |
| 2 | 1638002 | 2000000 |
| ... | ... | ... |

**Why is it low, and why different each time?** The line `counter = counter + 1` is one line of C, but the CPU runs three steps:

```
1. LOAD  counter   -> register      (read the current value)
2. ADD   register, 1                (compute value + 1)
3. STORE register  -> counter       (write it back)
```

If two threads interleave those steps, one increment is lost. This is a race condition:

```
counter starts at 100

Thread A: LOAD counter (reads 100)
Thread B: LOAD counter (reads 100)     <-- both read the SAME old value
Thread A: ADD -> 101
Thread B: ADD -> 101
Thread A: STORE counter = 101
Thread B: STORE counter = 101          <-- one increment is LOST

counter is now 101, but TWO increments happened. It should be 102.
```

The number of collisions is random, so the final count is random. Confirm the race with helgrind, and put its report on `counter` in your writeup:

```
gcc -g -pthread -o counter counter.c
valgrind --tool=helgrind ./counter
```

### Pass 2: Try `volatile`

A common first guess is that the compiler is keeping `counter` in a register, so marking it `volatile` will fix it. Change one line, rebuild, and run ten more times. Record the results.

```c
volatile int counter = 0;   /* Pass 2: does this fix the count? */
```

The count is still wrong and still changes. `volatile` solves a different problem. Three problems are easy to confuse:

| Problem | The question | Does `volatile` solve it? |
| --- | --- | --- |
| Visibility | When one thread writes, will another thread see the new value? | No. It only stops the compiler from caching the value in a register. It creates no happens-before relationship, so with a data race the other thread has no guarantee of seeing the write. |
| Atomicity | Does `counter = counter + 1` happen as one indivisible step? | No. `volatile` does not make read-modify-write atomic. |
| Reordering | Can the compiler or CPU move instructions around this access? | Only for the `volatile` access itself. It is not a general memory barrier. |

Our bug is an atomicity failure. `volatile` tells the compiler that a variable may change unexpectedly, so it should always read it from memory. It says nothing about making a compound operation atomic, and it gives no mutual exclusion. In C, `volatile` is for things like memory-mapped hardware registers and signal handlers, not for coordinating threads.

### Pass 3: Fix It with a Mutex

The missing piece is mutual exclusion: only one thread may run the load-add-store at a time. A `pthread_mutex_t` does that. We create it at run time with `pthread_mutex_init` and clean it up with `pthread_mutex_destroy`:

<!-- run: id=cs376-lab-volatile-2 viz=plain -->
```c
/* counter.c -- CORRECT version */
#include <stdio.h>
#include <pthread.h>

#define ITERATIONS 1000000

int counter = 0;               /* volatile is not needed once the mutex is correct */
pthread_mutex_t lock;          /* declare the lock */

void* increment(void* arg) {
    for (int i = 0; i < ITERATIONS; i++) {
        pthread_mutex_lock(&lock);     /* enter the critical section */
        counter = counter + 1;         /* now indivisible with respect to other threads */
        pthread_mutex_unlock(&lock);   /* leave the critical section */
    }
    return NULL;
}

int main() {
    pthread_t t1, t2;
    pthread_mutex_init(&lock, NULL);   /* runtime initialization */

    pthread_create(&t1, NULL, increment, NULL);
    pthread_create(&t2, NULL, increment, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    pthread_mutex_destroy(&lock);      /* release the lock's resources */
    printf("Final count: %d (expected %d)\n", counter, 2 * ITERATIONS);
    return 0;
}
```
[Visualize this example](https://billjr99.github.io/Ursinus-CS376/viz/#cs376-lab-volatile-2) <!-- code-viz link -->

Run it ten times. It should print 2000000 every time. Run helgrind again, and the race report should be gone.

Answer these in your README:

1. Why does the mutex fix the count when `volatile` did not? Answer in terms of atomicity and visibility.
2. The mutex version is slower. Time both with `time ./counter`. Where does the extra time go?
3. With the mutex in place, is `volatile` still needed on `counter`? Why or why not? Hint: lock and unlock already act as memory barriers that force visibility.

### Common Mistakes

- Believing `volatile` makes `counter++` thread-safe. It does not.
- Forgetting `-pthread` when you compile.
- Locking around the wrong region. Here, lock inside the loop, around the access to `counter`.
- Forgetting `pthread_mutex_destroy`, which leaks the lock's resources.
- Using `PTHREAD_MUTEX_INITIALIZER` when run-time setup is clearer. The [Threaded Programming assignment](../Assignments/Threads) explains why we prefer `pthread_mutex_init`.

### Makefile

Every target below must exist.

| Target | What it does |
| --- | --- |
| `make` | Compiles the broken and corrected programs with `-pthread` and no errors. |
| `make run` | Builds if needed and runs the corrected program, printing the final count. |
| `make test` | Builds if needed and runs both versions, or helgrind, showing pass or fail. |
| `make clean` | Removes executables, object files and core dumps. |

For more on why a semaphore or mutex is needed here, read Downey, *The Little Book of Semaphores*, [Chapter 3.7](https://greenteapress.com/semaphores/LittleBookOfSemaphores.pdf).

## What to Turn In

Make one Canvas submission. You work on your own.

1. One zip file with these at the top level:
   - The three `.c` versions: the broken program, the `volatile` attempt and the mutex fix.
   - `Makefile` with the targets above.
   - `README` with your tables of ten runs, the helgrind reports and your answers to the questions.
2. Use the exact names this page gives. Name everything else clearly and the same way throughout.
3. Leave out compiled files, core dumps, editor and OS files (`.DS_Store`, `*.swp`), old copies and large data files. If you submit a GitHub repository, add a `.gitignore` for them.

## How It Is Graded

The rubric at the bottom of this page has one row for each pass and each question, then rows for turning it in on time, documenting it, including every file, leaving out extras, organization and naming. Read the Proficient column before you submit.

## Self-Check

- Pass 1 and Pass 2 print counts below 2000000 that change from run to run.
- Pass 3 prints exactly 2000000 on all ten runs.
- Helgrind reports a race on `counter` for Passes 1 and 2, and none for Pass 3.
- `make clean` leaves only your source files.

## Glossary

- **Race condition:** a bug where the result depends on how threads happen to interleave.
- **Critical section:** code that touches shared data and must not be interrupted by another thread.
- **Mutual exclusion (mutex):** a lock that lets at most one thread into a critical section.
- **Atomicity:** an operation happens as one indivisible step. `counter = counter + 1` does not.
- **Visibility:** whether one thread's write can be seen by another thread.
- **Instruction reordering:** the compiler's or CPU's freedom to run instructions out of program order.
- **`volatile`:** a C qualifier that forces reads and writes to go to memory. It addresses visibility only.
- **Memory barrier:** an operation, such as a mutex lock or unlock, that limits reordering and forces visibility.
