---
layout: assignment
permalink: Assignments/Threads
title: "CS376: Operating Systems - Threaded Programming"

info:
  coursenum: CS376
  purpose: "Write threaded C programs, watch a race condition happen, and fix it with mutex locks. You practice the synchronization that every multi-core operating system depends on."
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
      preemerging: "No README, and almost no comments in the code."
      beginning: "The documentation is thin: it restates the code or leaves out how to build and run it."
      progressing: "The documentation covers the main parts and how to build and run, with one gap or unclear passage."
      proficient: "Complete and clear: a README that answers the questions, says how to build and run each part, and explains the volatile and locking choices, plus comments at each lock and unlock. It explains what each part does and why."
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

> **Core Concepts.** Concurrency makes multi-core systems powerful and dangerous. This assignment practices race conditions and synchronization with mutex locks. If you have not done the [Volatile Variables lab](../Labs/Volatile), do it first. It starts from deliberately broken code and shows you why a shared counter goes wrong and why `volatile` alone cannot fix it. Part 1 assumes those skills.

## What to Do

You write two threaded programs and a Makefile. Work alone. Plan on eight to ten hours. Do the parts in order.

### Setup: Create Locks with `pthread_mutex_init`

Create each lock at run time and release it when you finish:

```c
pthread_mutex_t lock;
pthread_mutex_init(&lock, NULL);   // second argument is the attribute set; NULL = defaults
// ... use the lock ...
pthread_mutex_destroy(&lock);      // free the lock's resources when done
```

You may have seen `pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;`. We prefer `pthread_mutex_init` for three reasons:

1. It returns an error code you can check.
2. It takes an attributes argument, so you can ask for other kinds of mutex later.
3. It works on locks you `malloc`, such as the ones on the linked list in Part 2. The static form only works on a declared variable.

Every `pthread_mutex_init` needs a `pthread_mutex_destroy`, and a `free` if you `malloc`ed the lock.

### Part 1: The Stadium Counter

One hundred people (threads) enter a stadium. Each gets up 1000 times and returns to their seat, passing a counter every time they sit down.

1. Write one threaded function and start it in 100 pthreads. Each thread adds 1 to a shared counter 1000 times. The counter starts at 0 and is declared `volatile`. If your system cannot start 100 threads, use fewer threads and more repeats.
2. Explain in your writeup why `volatile` matters here.
3. Increment through a pointer with the second or third form below. Do not use the first, because `++` runs before `*`:

```c
*value++; // BROKEN!!
```

```c
(*value)++;
```

```c
*value = *value + 1;
```

{:start="4"}
4. Run the program 10 times and time each run. Report the average runtime and the final counter on each run. It should be 100000, but it probably will not be.
5. Run the `valgrind` thread checker on it and include its report. What does it say is wrong?
6. Make a second version with a mutex lock inside the loop. Run it 10 times. Report the average runtime, the final counter (now it should be 100000) and how much slower it is.
7. Make a third version that locks and unlocks once per thread, outside the loop. Check the counter and report the average runtime. How does it compare to the other two?

### Part 2: The Office Hours Problem

A professor's office seats three students. Students arrive after a random time, for example after `sleep`ing. The professor does nothing else during office hours, so they block when no students are there. Once three students are in, additional students queue outside and block. They wake when a student leaves.

You only need student threads, not a professor thread. Use mutex locks and these pieces:

- A shared `int` counter of students in the office, starting at 0 and declared `volatile`. A mutex protects it.
- A shared `int` for the size of the waiting room, protected by the same mutex.
- A linked list of locks, one for each waiting student.

**When a student arrives**, lock the shared mutex first, then check the counter.

- If it is less than 3, increment it, unlock the mutex and enter the office.
- Otherwise, make a lock for this student:
  1. `malloc` a `pthread_mutex_t` and call `pthread_mutex_init(theMutex, NULL)`.
  2. Lock it once, so it is locked.
  3. Add it to the head of the linked list and increment the waiting room size.
  4. Unlock the shared mutex, then lock your new lock a second time. This blocks the thread until someone unlocks it. Why must you unlock the shared mutex first?

**When a student leaves**, lock the shared mutex and check the waiting room size.

- If it is greater than 0, remove the tail of the list (the student who has waited longest) and decrement the size. Unlock that lock to wake the student, then destroy and free it. Leave the office counter as it is, because one student left and another entered.
- If the list is empty, decrement the office counter.

At the end, destroy every remaining lock and free every list node.

Run `valgrind --tool=helgrind ./a.out` ([manual](https://valgrind.org/docs/manual/hg-manual.html)) and include the report. Also run the `valgrind` leak check and include that report. Both should be clean.

**Sleeping.** Sleeping a little in each thread's loop makes the log easier to read. This example sleeps 1 to 5 seconds. Put it in a function you can call:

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

**Avoid deadlock.** Lock the shared mutex before you check the counter. If you do not, the value can change before you act. Suppose you see 3 students in the office, and one of them leaves before you add your lock to the list. That student finds an empty list and never wakes you, so you block forever. Hold the mutex until just before you block on your own lock.

**Avoid races.** Lock the mutex every time you change a shared variable, including the linked list. Lock before and after each `push` or `remove`.

**Log.** Print a message before and after each lock and unlock. Add an `int id` to your `ThreadData` structure and set `threadData[i].id = i` when you create the threads, so each message can say who sent it.

### Part 3: Makefile

Write one makefile, or one for each program. Every target below must exist.

| Target | What it does |
| --- | --- |
| `make` | Compiles all programs with `-pthread`, with no errors. |
| `make run` | Builds if needed and runs your main program with a default input. |
| `make test` | Builds if needed and runs your tests, such as the stadium counter under helgrind, printing pass or fail. |
| `make clean` | Removes executables, object files and core dumps. |

For more on kernel synchronization, read Love, *Linux Kernel Development*, Chapters 8 and 9.

## What to Turn In

Make one Canvas submission. You work on your own.

1. One zip file with these at the top level:
   - The `.c` files for Parts 1 and 2.
   - `Makefile` with the targets above.
   - `README` with your answers to the questions on this page.
   - The helgrind reports for the racy Part 1 program and for your corrected programs, and the leak report for Part 2.
2. Use the exact names this page gives. Name everything else clearly and the same way throughout.
3. Leave out compiled files, core dumps, editor and OS files (`.DS_Store`, `*.swp`), old copies and large data files. If you submit a GitHub repository, add a `.gitignore` for them.
4. For the first draft, submit what you have so far, with your questions. For the final, add a note on what you changed after the feedback.

## How It Is Graded

The rubric at the bottom of this page has one row for each program and each question above, then rows for turning it in on time, documenting it, including every file, leaving out extras, organization and naming. Read the Proficient column before you submit.

## Self-Check

- Part 1 version 1 usually prints a counter below 100000, and helgrind reports a race. Versions 2 and 3 always print 100000.
- Part 2 prints a log in which no more than three students are ever in the office at once.
- Helgrind and the leak check report no errors on Part 2.
- `make clean` leaves only your source files.
