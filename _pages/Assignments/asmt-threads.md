---
layout: assignment
permalink: Assignments/Threads
title: "CS376: Operating Systems - Threaded Programming"

info:
  coursenum: CS376
  points: 100
  goals:
    - Design and implement a C program to simulate multiple threads
    - Use mutex locks to protect shared variables
    - Investigate the implications of race conditions in concurrent programming
    - Evaluate the performance impact of different synchronization techniques
    - Implement correct concurrent programs that coordinate using semaphores and condition variables
        
  first_draft:
    description: "A short first draft, scored 1 to 3 in each category. Submit it by its due date and use the feedback in your final draft."
    rubric:
      - description: "Plan"
        one: "No plan yet."
        two: 'A plan with gaps: some steps, but not how you will test them.'
        three: 'A clear plan: the steps, the data you need, and how you will check it works.'
      - description: "Part 1 counter program"
        one: "No threaded counter program yet."
        two: "The threads run, but the counts or loops differ from the assignment."
        three: "100 threads each add 1 to a shared counter 1000 times, and you report the first results."
      - description: "Part 2 started"
        one: "Part 2 is not started."
        two: "Part 2 has a student function, but the seat limit or waiting room is missing."
        three: "Part 2 has the seat counter with a mutex, and a plan for the waiting list of locks."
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
        two: 'Some comments or notes, but they restate the code or skip how to run it, or several names are unclear. Expected: comments on locks and the questions you can answer so far, and ThreadData with an id field and the mutex and counter names from the page.'
        three: 'Comments or notes explain what exists, what is missing, and how to run it, and names follow the assignment where it specifies them and are descriptive and consistent elsewhere. Expected: comments on locks and the questions you can answer so far, and ThreadData with an id field and the mutex and counter names from the page.'
      - description: "Files and organization"
        one: "Files are missing or dumped together with build output or old copies."
        two: 'The main files are present, with a few stray or misplaced items. Expected: your .c files, Makefile and notes.'
        three: 'Only the files needed for the draft are included, in a clear layout. Expected: your .c files, Makefile and notes.'
  rubric:
    - weight: 6
      description: 'Part 1 program: 100 threads, 1000 increments each, volatile shared counter'
      preemerging: "No thread program for Part 1 is submitted."
      beginning: "The threads run, but the counts, thread number or loop differ from the assignment."
      progressing: "The program runs as described, but the pointer increment is written wrongly or the volatile explanation is thin."
      proficient: "One threaded function runs in 100 pthreads, each adds 1 to a volatile shared counter 1000 times with the increment written correctly ((*p)++ or *p += 1), and the writeup explains why volatile is used."
    - weight: 5
      description: "Part 1 timing and counter results over 10 runs"
      preemerging: "No run results are reported."
      beginning: "Some runs are reported, but there is no average or only one result is shown."
      progressing: "The runs and the average are given, but one number is missing or the counts per run are not listed."
      proficient: "The unlocked version is run 10 times; each run's counter and the average runtime are reported in a table or list."
    - weight: 6
      description: 'Mutex versions: lock inside the loop, then once per thread'
      preemerging: "No mutex version fixes the counter."
      beginning: "Only one mutex version works or reports results."
      progressing: "Both versions work and give 100000, but one average or the comparison is missing."
      proficient: "Two fixed versions exist (lock inside the loop, then lock once per thread outside it), each gives 100000, and each has its 10-run average and a comparison of speeds with the first version."
    - weight: 5
      description: 'Mutex setup: pthread_mutex_init and pthread_mutex_destroy'
      preemerging: "Mutexes are not initialized or destroyed."
      beginning: "Some mutexes use pthread_mutex_init, and others use the static initializer."
      progressing: "init and destroy are used, but one mutex is not destroyed or freed, or a return value is ignored."
      proficient: "Every mutex is created with pthread_mutex_init (return code checked) and released with pthread_mutex_destroy, malloc'ed mutexes are freed, and the static initializer is not used."
    - weight: 8
      description: 'Part 2: office hours counter with three seats'
      preemerging: "No office hours simulation is submitted."
      beginning: "A student thread runs, but the limit of 3 is not enforced."
      progressing: "The seat limit works in most runs, but the counter is read or changed once without the lock."
      proficient: "A shared volatile counter protected by a mutex lets a student enter when the count is under 3, and the student decrements it when leaving; the output shows at most 3 students in the office."
    - weight: 8
      description: 'Part 2: waiting room as a linked list of locks'
      preemerging: "There is no waiting room."
      beginning: "A list of locks exists, but students block or wake incorrectly."
      progressing: "The waiting room works in normal runs, but the wake-up order, the destroy or the free is wrong in one case."
      proficient: "A student who finds 3 inside mallocs a mutex, locks it twice, adds it to the head of a linked list, and blocks; a leaving student removes the tail lock, unlocks it, destroys and frees it, and the count stays the same on a wake-up."
    - weight: 5
      description: 'Deadlock and race freedom: lock before checking and updating shared data'
      preemerging: "Shared data is not protected."
      beginning: "Some shared updates are unprotected, and runs sometimes hang or give wrong counts."
      progressing: "Locking is correct in most places, with one check made before taking the lock."
      proficient: "The mutex is taken before every check and update of the counters and the list, and released just before blocking on another lock; runs finish without deadlock."
    - weight: 4
      description: "Logging with thread ids"
      preemerging: "No log output explains what threads do."
      beginning: "Some logging exists, but without ids."
      progressing: "Most events are logged with ids, but one is missing."
      proficient: "Each thread has an id in its ThreadData, and the output logs arrival, entering, waiting and leaving with that id so a reader can follow the order."
    - weight: 6
      description: 'Answers to the assignment questions: runtimes, results, observations'
      preemerging: "The questions are not answered."
      beginning: "Some answers are given, but without numbers or reasons."
      progressing: "Most questions are answered with numbers, with one answer missing or unsupported."
      proficient: "The written answers give each requested number and observation (counter values, averages, how much slower, what changed when locks move) and tie each one to your results."
    - weight: 5
      description: 'Valgrind reports: thread checker and leak check'
      preemerging: "No valgrind report is included."
      beginning: "One report is included, or the reports lack the command and a short reading of them."
      progressing: "Two of the three reports are included, with commands."
      proficient: "A helgrind report for the unlocked program (showing the race), a helgrind report for Part 2, and a leak-check report with no leaks are included, each with the command you ran."
    - weight: 4
      description: 'Makefile: build and run targets'
      preemerging: "No Makefile is submitted."
      beginning: "A build target works, but run or test is missing."
      progressing: "Three of the four targets work for both programs."
      proficient: "make, make run, make test and make clean exist, build both programs, run them with observable output, and clean up."
    - weight: 5
      description: "Submitted on time"
      preemerging: "Submitted after the deliverable closed (more than 10 days late, or in finals week), or never submitted."
      beginning: "Submitted 4 to 10 days after the due date, so the late penalty of 10% per day is 40% or more."
      progressing: "Submitted 1 to 3 days after the due date, so a late penalty of 10% to 30% applies."
      proficient: "Submitted on or before the due date and time, with no late penalty."
    - weight: 4
      description: "Submission logistics"
      preemerging: "Nothing usable reaches Canvas, or the submission cannot be opened."
      beginning: 'Several directions are not followed: for example the wrong file type, work split across repeated or separate submissions, or a program, the Makefile, the writeup or a valgrind report missing from the submission.'
      progressing: "One submission in the right place, with one small slip, such as a file that needs renaming or a link that does not open."
      proficient: "One Canvas submission in the format the assignment asks for (a zip with the .c files, Makefile, README or writeup and the valgrind reports); every file and link opens on the first try."
    - weight: 6
      description: "Documentation"
      preemerging: "No README, and the code has almost no comments."
      beginning: 'The documentation is present but thin: it restates the code or leaves out how to build and run it (expected: a README that answers the questions, says how to build and run each part, and explains the volatile and locking choices, plus comments at each lock and unlock).'
      progressing: 'Documentation covers the main parts and how to build and run, with one gap or unclear passage (expected: a README that answers the questions, says how to build and run each part, and explains the volatile and locking choices, plus comments at each lock and unlock).'
      proficient: 'Complete and clear: a README that answers the questions, says how to build and run each part, and explains the volatile and locking choices, plus comments at each lock and unlock. It says what each part does and why, how to build and run, and what output to expect.'
    - weight: 4
      description: "All required files included"
      preemerging: "Half or more of the required items are missing or will not open."
      beginning: "One or two required items are missing or will not open."
      progressing: "Every required item is present, but one is incomplete, for example an empty section or an unfinished file."
      proficient: 'Every required item is present, complete and opens: the Part 1 and Part 2 programs, Makefile, README with answers, and the valgrind reports.'
    - weight: 3
      description: "Nothing extraneous"
      preemerging: 'The real files are buried in clutter: build output, compiled binaries, virtual environments, large data or old copies.'
      beginning: "Several unneeded items are included, such as object files, core dumps, editor or OS files (.DS_Store, *.swp) or duplicate copies."
      progressing: "One or two stray items are included, for example one compiled binary or a backup file."
      proficient: 'Only the required files are included: no build output, compiled files, core dumps, editor or OS files, duplicate or old copies, large data files, or secrets.'
    - weight: 3
      description: "Organization"
      preemerging: "Files are dumped without structure, or one file mixes unrelated work so a reader cannot find anything."
      beginning: 'A structure exists but is inconsistent: the files is hard to follow, or indentation and formatting change from file to file.'
      progressing: "The layout is clear, with one inconsistency in order, indentation or file placement."
      proficient: "Part 1 and Part 2 programs are separate, clearly named files with the Makefile, README and reports beside them; order, indentation and formatting are consistent, and a reader finds each part without asking."
    - weight: 3
      description: "Naming"
      preemerging: "Names the assignment specifies are ignored, and other names are cryptic or misleading (for example a.out, test1, x1, final2)."
      beginning: "Several names the assignment specifies are not used (ThreadData with an id field, the numstudents counter and descriptive names for locks, lists and functions), or many other names are unclear, and some are cryptic single letters."
      progressing: "The names the assignment specifies are used, and other names are descriptive, with a few exceptions or one inconsistency."
      proficient: "The names the assignment specifies are used exactly (ThreadData with an id field, the numstudents counter and descriptive names for locks, lists and functions); every other name is descriptive and follows one reasonable convention of your choosing, applied consistently, and any commits have meaningful messages."
    - weight: 10
      description: "Use of first-draft feedback"
      preemerging: "No sign that the first-draft feedback was read, and the revision does not mention it."
      beginning: "The feedback is mentioned, but the revision changes little."
      progressing: "The revision changes things in response to the feedback, and a short note says what changed and why."
      proficient: "The revision responds to the feedback throughout, and a short reflection says what changed, what did not, and why."
  readings:
    - rlink: https://makefiletutorial.com/
      rtitle: Makefile Tutorial
    - rlink: ../Labs/Volatile
      rtitle: "Warmup Lab: Volatile Variables and Thread Visibility"
      
tags:
  - concurrent

---

> **Core Concepts - why this matters.** This assignment reinforces the essential OS topics of *concurrency*, *race conditions*, and *synchronization with mutex locks, semaphores, and condition variables*. These are the ideas that make multi-core operating systems both powerful and dangerous. If you have not yet done the [Volatile Variables lab](../Labs/Volatile), start there: it walks you through *why* a shared counter goes wrong and *why `volatile` alone cannot fix it* before you tackle the larger problems below.

> **New to threads?** Complete the [Volatile Variables and Thread Visibility lab](../Labs/Volatile) first. It starts from deliberately broken code and guides you through observing a race condition, understanding the difference between visibility and atomicity, and fixing it with a mutex - exactly the skills Part 1 assumes.

## Initializing Your Mutex Locks: Use `pthread_mutex_init`

Throughout this assignment, create your mutex locks at runtime with `pthread_mutex_init` and release them with `pthread_mutex_destroy`:

```c
pthread_mutex_t lock;
pthread_mutex_init(&lock, NULL);   // second argument is the attribute set; NULL = defaults
// ... use the lock ...
pthread_mutex_destroy(&lock);      // free the lock's resources when done
```

You may have seen the static form `pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;` elsewhere. **Prefer `pthread_mutex_init` in this course** for three reasons:

1. **It returns an error code** you can check, so you learn immediately if initialization failed (the static initializer gives you no such feedback).
2. **It accepts an attributes argument**, letting you request recursive or error-checking mutexes later without rewriting your declarations.
3. **It is the only option for dynamically allocated mutexes** - for example, the locks you `malloc` and place on a linked list in Part 2. `PTHREAD_MUTEX_INITIALIZER` can only initialize a statically declared mutex, so using `pthread_mutex_init` everywhere keeps your code consistent.

Whenever you `pthread_mutex_init` a lock, be sure to `pthread_mutex_destroy` it when you are finished, and `free` it if you `malloc`'ed it.

## Part 1: Introduction to Concurrent Programming

Write a program in C to simulate 100 people (threads) that enter a stadium.  They get up a few times, let's say 1000 times (for food, etc.), and return to their seats.  They pass through a counter each time they return to their seat.  Write a program that consists of one threaded function that you invoke via 100 pthreads.  That threaded function should increment a shared variable (initialized to 0, and declared as a `volatile` variable), 1000 times each.  Note - if your system does not allow you to spawn so many threads, you may use fewer threads and/or a larger number of "times they get up."

Be sure to declare this variable `volatile`, and describe in your writeup why this is important.  Also, when you increment a variable that is a pointer to an integer (or a long integer, etc.), do not do:

```c
*value++; // BROKEN!!
```

This is because the `++` operator takes precedence over the dereference `*` operator, so it will execute first!  Do one of these instead:

```c
(*value)++;
```

or

```c
*value = *value + 1;
```

Run this program 10 times, and time the runs.  What is the average runtime of these runs?  Also, record the final output of the counter.  It should be 100000, but it likely will not be.  What was it on each run?

### Correcting the Race Condition with Mutex Locks

What is the problem with this program?  Use the `valgrind` thread checker to identify the program's thread failures, and provide the report showing the problems it identified.

Now, create a new version of your program, and using `mutex` locks (lock inside the loop), fix the code, and re-run it 10 times.  Again, time the runs, and give the average runtime.  As before, give the final output of the counter (this time, it really should be 100000).  How much slower was this program than the one without mutex locks? 

Now, in a new version of the program, move the locks so that they lock and unlock only once per thread (outside the loop).  Verify the correct value is still obtained, and find the average runtime over 10 runs again.  What do you observe as compared to the other two versions?

## Part 2: The Office Hours Problem

Consider the following problem: your professor has a small office that can seat three students simultaneously.  During office hours, students arrive after a random duration (perhaps after "`sleep`ing" for a random amount of time!) to the professor's office to ask questions and have disucssion.  Professors do no other work during their office hours, so they simply block if no students are there and until one arrives.  Once the professor is working with three students simultaneously, additional students will queue up outside by blocking; they are awoken when a student leaves the office.

Using mutex locks, implement a solution to this problem.  To do this, create a shared `int` variable representing a counter of the number of students waiting for office hours.  This variable is initially 0 and should be protected by a mutex lock (also accessible to all threads, just like the shared counter).

The threaded function should check the value of this counter.  If it is less than 3, increment the variable and enter the office (by proceeding through the function).  Decrement the variable right before you return, simulating leaving the office.  Don't forget to lock your mutex when accessing this variable!

If the shared counter is greater than or equal to 3, `malloc` a new lock and insert it at the head of a linked list.  Increment a new shared variable representing the number of students in the waiting room (also known as the size of the linked list!).  Again, don't forget to protect this access with a mutex!  Lock the lock twice (once to lock it, and once more to block on it -- since you want to wait outside the office for a seat to open up!).  Hint: protect adding the node to the linked list with your mutex, but be sure to unlock the mutex right before locking your new waiting room lock the second time (why?).

When a student leaves the office, check the size of the waiting room queue.  If it is greater than 0, remove the tail of the linked list (the student who was waiting the longest), and decrement the waiting room size (again, all protected by a mutex!).  Unlock the lock you just popped off of the linked list to "wake up" the student in the waiting room.  Be sure to destroy this lock so that you free the resources it was using.  If you wake up a student, leave the shared counter at its current value (since you left and another student entered, the count stays the same!).  If the waiting queue is empty and you do not wake up a student, decrement the shared counter (to reflect that you have left).  Be sure to protect this shared counter with a shared mutex lock, and to declare the shared counter as `volatile`!

Run your program using the [`valgrind` thread checker](https://valgrind.org/docs/manual/hg-manual.html); specifically, by running `valgrind --tool=helgrind ./a.out`, and provide the report.  Be sure to destroy all your mutexes at the end of your program and free your dynamically allocated memory.  Use the `valgrind` leak check to verify you have no memory leaks, and include this report in your submission. 

### What to Do

To solve this problem, it is not necessary to implement a professor thread (only a student thread).  If a student arrives and sees that `numstudents < 3`, increment `numstudents` and enter the office without blocking (other than to lock the mutex to protect `numstudents`, of course).  When a student needs to wait for the professor (i.e., `numstudents >= 3`), you can create a lock for the student thread to block on.  To do this, when it is time for a thread to block and wait, you'll:

1. `malloc` a `pthread_mutex_t` and call `pthread_mutex_init(theMutex, NULL)` to initialize it (assuming you called the `pthread_mutex_t*` variable `theMutex`).
2. Lock the mutex once (so it's locked)
3. Add that mutex to the linked list
4. Lock it again (so your thread blocks on it).  

When a student leaves the office, they can check if the linked list is not `NULL`.  If it's not `NULL`, then remove a lock off of the linked list, and unlock it (which releases the next student waiting outside to come in).  If it is `NULL`, decrement the shared counter (again, in a mutex lock to protect the variable).

By the end of your program, loop over the linked list of mutex locks (or once you unlock the mutex for the final time), and call `pthread_mutex_destroy(theMutex)` followed by a `free` of the linked list item or mutex you `malloc`'ed.

### Causing a Thread to Sleep

It may be helpful to have your threads sleep occasionally in their loops so that the print statements are easier to read.  You can use the `sleep` and `rand` functions to do this.  An example is given below that will sleep for a minimum period of 1 to 5 seconds.  I recommend incorporating this into a function that you can call on-demand.  

<!-- run: id=cs376-asmt-threads-1 viz=c -->
```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

int main() {
    // Initialize the random number generator with the current time
    srand(time(NULL));

    // Generate a random number between 1 and 5
    int sleepTime = rand() % 5 + 1;

    // Inform the user about the sleep time
    printf("The program will sleep for %d seconds.\n", sleepTime);

    // Sleep for the determined number of seconds
    sleep(sleepTime);

    // Inform the user that the program has finished sleeping
    printf("The program has woken up.\n");

    return 0;
}
```
[Visualize this example](https://billjr99.github.io/Ursinus-CS376/viz/#cs376-asmt-threads-1) <!-- code-viz link -->

### Avoding Deadlocks

Be sure you lock the shared mutex lock **before** checking the value of things like the number of students waiting outside, or in the office!  If you do not, you might observe a certain value in that variable, and then proceed, but before you finish, that value could change.  This could be problematic if, for example, you observe that 3 students are in the office, and create a mutex to add to the waiting room linked list (to wait on).  But one of the threads "in the office" could finish before you create and add this lock to the linked list!  If that happens, you'll block on it, but that other thread will not unlock you when it leaves (because it will think the linked list is empty, or doesn't have your lock on it).  Acquire that mutex, and be sure to release it just before you block on any other locks.

### Avoiding Race Conditions

Similarly, be sure to lock the mutex any time you update a shared variable.  That includes the linked list!  You can lock and unlock before and after calling `push` or `remove` from your linked list, using the shared mutex you had used previously.

### Logging

It's a good idea to put print statements in your program to log what your threads do.  I like to add them before and after my mutex lock and unlock calls.  I suggest adding an `int id` to your `ThreadData` structure, and set `threadData[i].id = i` when you create your threads.  That way, you can `printf` the `data->id` field in your log messages inside your thread function!

## Part 3: Makefile

Write a makefile to compile and run your programs.  You may write separate makefiles for each program, if you prefer, but each should have a target to build the program, and one to run/test the program.

### Makefile Requirements

Your submission must include a `Makefile` supporting the following standard targets:

| Target       | What it must do                                                                       |
| ------------ | ------------------------------------------------------------------------------------- |
| `make`       | Compile all programs with `-pthread`, with no errors.                                  |
| `make run`   | Build if needed and run your primary program with a representative default input.      |
| `make test`  | Build if needed and run your test cases (e.g., the stadium counter under helgrind), printing observable pass/fail output. |
| `make clean` | Remove all executables, object files, and core dumps so a fresh `make` starts clean.   |

## What to Turn In

Make one Canvas submission for this assignment. You work on your own unless the page says otherwise.

1. A single zip file (name it clearly), with the files below at one level (no extra enclosing folders):
   - The `.c` files for Part 1 and Part 2
   - `Makefile` with the targets in the Makefile Requirements table above
   - `README` (or writeup) with your answers to the questions on this page
   - The valgrind (helgrind) reports for the racy Part 1 program and for your corrected programs
2. Where this page names a file, use that exact name. Otherwise name files clearly and use the same convention throughout.
3. Leave out build output and compiled files (object files, executables, core dumps), editor and OS files such as `.DS_Store` and `*.swp`, old copies, and large data files. If you submit a GitHub repository instead of a zip, add a `.gitignore` for these files.
