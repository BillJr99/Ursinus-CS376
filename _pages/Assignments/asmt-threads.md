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
        two: "A plan with gaps: some steps, but not how you will test them."
        three: "A clear plan: the steps, the data you need, and how you will check it works."
      - description: "Working start"
        one: "Little or no code runs yet."
        two: "Part of the program runs, or it runs only on the simplest case."
        three: "The core of the program runs on a simple case, and you can show it."
      - description: "Questions for feedback"
        one: "No questions or notes."
        two: "A question or a blocker is described, but not what you tried."
        three: "Specific questions about what is hard, with what you already tried."
  rubric:
    - weight: 18
      description: Program Correctness
      preemerging: The program does not compile or runs with significant errors.
      beginning: The program compiles but does not function as expected, showing incorrect behavior or outputs.
      progressing: The program runs with minor issues; some elements of thread coordination or synchronization are not implemented correctly.
      proficient: The program runs correctly, handling thread synchronization effectively and producing accurate outputs as per the assignment requirements.
    - weight: 18
      description: Proper Thread Coordination
      preemerging: Thread coordination is absent or implemented incorrectly, leading to severe race conditions or deadlocks.
      beginning: Basic thread coordination is implemented, but it's prone to occasional race conditions or inefficiencies.
      progressing: Thread coordination is mostly correct, with minor issues in handling synchronization or resource sharing.
      proficient: Excellent implementation of thread coordination, demonstrating a strong understanding of synchronization mechanisms, preventing race conditions and deadlocks.
    - weight: 18
      description: Answering Assignment Questions
      preemerging: Responses to the assignment questions are missing or largely incorrect.
      beginning: Partially correct responses to the assignment questions, but lacking in detail or accuracy.
      progressing: Responses address most of the assignment questions accurately, with some gaps in thoroughness or detail.
      proficient: Comprehensive and accurate responses to all assignment questions, demonstrating deep understanding and analysis.
    - weight: 9
      description: Inclusion of Valgrind Report
      preemerging: No Valgrind report is included in the submission.
      beginning: A Valgrind report is included but is incomplete or shows significant memory leaks or errors.
      progressing: The Valgrind report is complete, showing minor memory issues or warnings.
      proficient: A comprehensive Valgrind report is included, demonstrating effective memory management with no leaks or errors.
    - weight: 13.5
      description: Writing a README
      preemerging: README is absent or lacks basic instructions on how to run the program.
      beginning: README includes some instructions, but they are unclear or incomplete.
      progressing: README is well-written with clear instructions on running the program, but lacks some details or explanations.
      proficient: A comprehensive README is provided, with detailed, clear instructions on how to run the program and explanations of its functionality.
    - weight: 13.5
      description: Providing a Makefile
      preemerging: No Makefile is provided, or it fails to compile the program.
      beginning: Makefile is provided but has errors or lacks functionality for easy compilation.
      progressing: Makefile compiles the program correctly but lacks advanced features or is not fully optimized.
      proficient: An excellent Makefile is provided, facilitating easy compilation and offering features such as clean, build, and test options.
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
