---
layout: assignment
permalink: Projects/Mailbox
title: "CS376: Operating Systems - Interprocess Communication via a Mailbox"

info:
  coursenum: CS376
  points: 100
  goals:
    - To copy data between user and kernel memory space
    - To manipulate process state to block and unblock processes until events occur
    - To implement an interprocess communication mechanism via a mailbox
    - To implement kernel linked lists and dynamic memory allocation

  rubric:
    - weight: 9
      description: "mymessage struct, per-task list and wait queue"
      preemerging: "No message data structure is added."
      beginning: "A struct exists, but not attached to task_struct."
      progressing: "The struct and fields exist, but one is not initialized in do_fork."
      proficient: "A mymessage struct holds the char* message and its size, task_struct gets a list and a wait_queue_head_t, and both are initialized in do_fork."
    - weight: 9
      description: "Copying between kernel and user space"
      preemerging: "No copying is done between spaces."
      beginning: "Pointers are dereferenced directly in one direction."
      progressing: "The copies are correct, but one return value is not checked."
      proficient: "copy_from_user and copy_to_user move the message, their return values are checked, and the buffer is allocated with the size n."
    - weight: 9
      description: "Thread safety with locks and atomic blocks"
      preemerging: "The list is unprotected."
      beginning: "A lock exists, but is not used consistently."
      progressing: "Most list operations are locked, with one gap."
      proficient: "Every list operation runs under a lock (spinlock or mutex) and sleeping or waking is done without holding a spinlock."
    - weight: 12
      description: "mysend and myreceive behavior"
      preemerging: "Neither syscall is implemented."
      beginning: "Only one of the two syscalls works."
      progressing: "Both work for the main case, with one rule (the size limit or the return value) wrong."
      proficient: "mysend finds the task by pid and delivers the message; myreceive blocks until a message arrives and returns the number of bytes read, up to n; behavior matches the page's description."
    - weight: 8
      description: 'Syscall integration: registered in all three places'
      preemerging: "The syscalls are not registered."
      beginning: "Registration is in one or two places, so the syscall returns -ENOSYS."
      progressing: "Registration is complete, but the wrappers or the build have one issue."
      proficient: "The syscalls are declared in syscalls.h, added to the syscall table, and given numbers in unistd.h, and the kernel builds and boots with them and wrapper functions in a user library."
    - weight: 8
      description: 'User test program: fork, send to the child, child receives and prints'
      preemerging: "There is no test program."
      beginning: "A test program calls the syscalls but does not show a message arriving."
      progressing: "The program works, but prints the message wrongly, or only without a fork."
      proficient: "A program forks a child, sends it a char* message through the wrappers, the child receives and prints it, and the printed message matches what was sent."
    - weight: 6
      description: 'Defensive code: bad pid, NULL buffer, oversized n, cleanup'
      preemerging: "Errors are not handled."
      beginning: "One error case is handled."
      progressing: "Most error cases are handled."
      proficient: "Each error case returns an error value without crashing the kernel, and memory is freed after receive and when the task exits."
    - weight: 8
      description: "Wait queue for blocking receive"
      preemerging: "Receive does not block."
      beginning: "Waiting is done by a busy loop."
      progressing: "The wait queue works, but the wake condition is not rechecked."
      proficient: "myreceive sleeps on the task's wait queue when no message is present, mysend wakes it, and the wake condition is rechecked after waking."
    - weight: 3
      description: 'Makefile: make, make run, make test, make clean'
      preemerging: "No Makefile is submitted."
      beginning: "One or two targets work; the others are missing or fail."
      progressing: "Three of the four targets work as described."
      proficient: "All four targets work as the Makefile Requirements table says, and make test builds the wrappers and the test program and prints pass/fail output."
    - weight: 5
      description: "Submitted on time"
      preemerging: "Submitted after the deliverable closed (more than 10 days late, or in finals week), or never submitted."
      beginning: "Submitted 4 to 10 days after the due date, so the late penalty of 10% per day is 40% or more."
      progressing: "Submitted 1 to 3 days after the due date, so a late penalty of 10% to 30% applies."
      proficient: "Submitted on or before the due date and time, with no late penalty."
    - weight: 4
      description: "Submission logistics"
      preemerging: "Nothing usable reaches Canvas, or the submission cannot be opened."
      beginning: 'Several directions are not followed: for example the wrong file type, work split across repeated or separate submissions, or the kernel patch, the wrapper library, the test program, the Makefile or the README missing from the submission.'
      progressing: "One submission in the right place, with one small slip, such as a file that needs renaming or a link that does not open."
      proficient: "One Canvas submission in the format the assignment asks for (a patch of your kernel changes, the user-space wrapper and test program, the Makefile and the README, as the assignment directs); every file and link opens on the first try."
    - weight: 6
      description: "Documentation"
      preemerging: "No README, and the code has almost no comments."
      beginning: 'The documentation is present but thin: it restates the code or leaves out how to build and run it (expected: a README that says how to apply the patch, build, boot and run the test, plus comments on each kernel change, especially locking and user-space copies).'
      progressing: 'Documentation covers the main parts and how to build and run, with one gap or unclear passage (expected: a README that says how to apply the patch, build, boot and run the test, plus comments on each kernel change, especially locking and user-space copies).'
      proficient: 'Complete and clear: a README that says how to apply the patch, build, boot and run the test, plus comments on each kernel change, especially locking and user-space copies. It says what each part does and why, how to build and run, and what output to expect.'
    - weight: 4
      description: "All required files included"
      preemerging: "Half or more of the required items are missing or will not open."
      beginning: "One or two required items are missing or will not open."
      progressing: "Every required item is present, but one is incomplete, for example an empty section or an unfinished file."
      proficient: 'Every required item is present, complete and opens: the kernel patch, the wrapper library, the test program, Makefile and README.'
    - weight: 3
      description: "Nothing extraneous"
      preemerging: 'The real files are buried in clutter: build output, compiled binaries, virtual environments, large data or old copies.'
      beginning: "Several unneeded items are included, such as object files, core dumps, editor or OS files (.DS_Store, *.swp) or duplicate copies."
      progressing: "One or two stray items are included, for example one compiled binary or a backup file."
      proficient: 'Only the required files are included: no build output, compiled files, core dumps, editor or OS files, duplicate or old copies, large data files, or secrets.'
    - weight: 3
      description: "Organization"
      preemerging: "Files are dumped without structure, or one file mixes unrelated work so a reader cannot find anything."
      beginning: 'A structure exists but is inconsistent: the changes is hard to follow, or indentation and formatting change from file to file.'
      progressing: "The layout is clear, with one inconsistency in order, indentation or file placement."
      proficient: "Kernel changes are grouped by file (sched.h, sched.c, syscall registration), and user-space code is separate with the Makefile and README at the top level; order, indentation and formatting are consistent, and a reader finds each part without asking."
    - weight: 3
      description: "Naming"
      preemerging: "Names the assignment specifies are ignored, and other names are cryptic or misleading (for example a.out, test1, x1, final2)."
      beginning: "Several names the assignment specifies are not used (mymessage, msg_queue, mysend and myreceive as the page names them, and wrapper names that match their syscalls), or many other names are unclear, and some are cryptic single letters."
      progressing: "The names the assignment specifies are used, and other names are descriptive, with a few exceptions or one inconsistency."
      proficient: "The names the assignment specifies are used exactly (mymessage, msg_queue, mysend and myreceive as the page names them, and wrapper names that match their syscalls); every other name is descriptive and follows one reasonable convention of your choosing, applied consistently, and any commits have meaningful messages."

  readings:
    - rlink: "https://web.archive.org/web/20220705071626/https://wiki.tldp.org/static/kernel_user_space_howto.html#Implementation-8"
      rtitle: "Kernel Space - User Space Interfaces"
    - rlink: "https://www.oreilly.com/library/view/linux-device-drivers/0596000081/ch10s05.html"
      rtitle: "Kernel Linked Lists"
    - rlink: https://litux.nl/mirror/kerneldevelopment/0672327201/app01lev1sec4.html
      rtitle: "Traversing Linked Lists (in Linux)"
    - rlink: https://www.linuxjournal.com/article/5833
      rtitle: "Kernel Locking Techniques by Robert Love"
    - rlink: https://tldp.org/HOWTO/html_single/Implement-Sys-Call-Linux-2.6-i386/
      rtitle: "Implementing a System Call or Linux 2.6 for i386"
    - rlink: https://litux.nl/mirror/kerneldevelopment/0672327201/ch11lev1sec4.html
      rtitle: "kmalloc()"
    - rlink: https://archive.kernel.org/oldlinux/htmldocs/kernel-api/API-list-for-each-entry-safe.html
      rtitle: "list_for_each_entry_safe()"  

tags:
  - linux
  - kernel
  - project

---

> **Core Concepts - why this matters.** This project reinforces the essential OS topics of *interprocess communication (IPC)*, *the user/kernel memory boundary*, *blocking and waking processes*, and *kernel data structures and locking*. You will build a mailbox using the kernel's intrusive linked list and wait queues - read the [Kernel Linked Lists, Locking, and File Data Structures](../KernelDataStructures) reference first, as it walks through `struct list_head`, `container_of`, and the spinlock-vs-mutex decision using this very mailbox as its worked example.

You will write a kernel module or component that enables us, via syscalls, signals, or other mechanism, to communicate between two processes.  You will implement a mailbox with `send` and `receive` capabilities.  `receive` shall be a blocking call, which blocks until a message is received.  There is **no barrier** in this project: the only synchronization requirement is that `myreceive` blocks until a message arrives (and, optionally, that `mysend` blocks until its message is received). You do not need to make all senders and receivers rendezvous at a common point - each send/receive pair stands on its own.

Implement the following functions:
- `void mysend(pid_t pid, size_t n, __user char* buf)`
- `long myreceive(size_t n, __user char* buf)`

Here, `pid` is the pid you wish to send a message to.  Look up the `task_struct` corresponding to that pid.  I recommend writing a function to find a `task_struct` by its pid to help you:

```c
struct task_struct *find_task_by_pid(pid_t pid) {
    struct task_struct *task;
    for_each_process(task) {
        if (task->pid == pid) {
            return task;
        }
    }
    return NULL;
}
```

You will create (perhaps in `include/linux/sched.h`) a `struct` containing a `char*` message and an `int` size of the message.  Let's call it `mymessage`.  Add a linked list to `task_struct` of these `mymessage` data structures.  You can initialize it in `do_fork`.  Similarly, add a `wait_queue_head_t` to `task_struct` in order to wait for a message to arrive, and initialize this in `do_fork` as well.

## Receive Syscall
When receiving, `n` specifices the number of bytes to send, and the maximum number of bytes to read.  `buf` is the buffer to send, and is a pointer to a char buffer that `myreceive` will assume has been properly `malloc`'ed.  

## Send Syscall

For this project, you are only required to start out by receiving messages that have already been sent.  That is, a call to `mysend` before you call `myreceive` should result in the message being missed.  However, you can implement your calls in one or more of two ways to resolve this:

1. Have `mysend` block until `myreceive` receives the message.
2. For extra credit (and in addition to the option above), allow `mysend` not to block but instead queue the message so that a late call to `myreceive` will not block, but rather deliver one of the queued messages.  In this case, if `myreceive` is called and no message is available, return `0` as the number of bytes read rather than blocking.  You can specify a parameter to `myreceive` that indicates if it should block or use the queue, or write a separate version of `myreceive`.

## Testing Your Syscalls

To test, write a program that `fork`s a child and sends a `char*` message to that child.  The child can receive and print the message.

## What to Do

You can make modifications directly to `sched.c` and `sched.h` to add the logic for `mysend` and `myreceive` system calls, including any necessary data structures for message queuing.  I suggest the following workflow:

### Add a `mymessage` data structure in `sched.h` 

Define a structure to represent a message and a queue to hold messages for a process.  This struct should contain the `pid_t` of the sender, the `size_t` size of the message, and a `char*` to hold the address of the message itself.  

### Create a Kernel Linked List of these `mymessage` structures

Add a `struct list_head` to the `mymessage` structure, and create a `message_queue` that contains a `struct list_head` and a `wait_queue_head_t` for blocking on `myreceive`.

This data structure might look like this:

```c
struct mymessage {
    pid_t sender_pid;
    size_t size;
    char* msg;
    struct list_head list;
};

struct message_queue {
    struct list_head messages;
    wait_queue_head_t wait;
};
```

### Modify the `struct task_struct` in `sched.h` to include a pointer to your `struct message_queue` structure called `msg_queue`

You can add this pointer anywhere within the `struct`.  Initialize these in `do_fork` like this, after the call to get a `task_struct* p` returned from `copy_process`, and inside the error check statement `if(!IS_ERR(p))` that ensures that this process was established correctly:

```c
// These statements assume you've named your variables as we have above; adjust as needed
p->msg_queue = kmalloc(sizeof(struct message_queue), GFP_KERNEL);
INIT_LIST_HEAD(&(p->msg_queue->messages));
init_waitqueue_head(&(p->msg_queue->wait));
```

### Create System Calls for `mysend` and `myreceive` in `sched.c` 

These will contain the logic to append a message to a destination task's message queue (denoted by the `pid`), and to receive a message from your own current message queue from a particular specified `pid` (or from any process if the `pid` parameter is `-1`).  `myreceive` returns the number of bytes read, or `-1` on error.  

Here are the function prototypes for `mysend` and `myreceive`:

```c
asmlinkage void sys_mysend(pid_t pid, int n, const char __user *buf);
asmlinkage long sys_myreceive(int n, char __user *buf);
```

### Register your System Calls

Add entries for your two system calls to the syscall table, as before.  As usual, copy your function prototypes to `include/linux/syscalls.h`, and add an entry to `arch/i386/kernel/syscall_table.S` with an entry `.long sys_mysyscall` with the name of each of your syscalls.  To call these syscalls by name, add the following snippet to `include/asm-x86_64/unistd.h` for each syscall:

```c
#define __NR_mysyscall ^^^ //(where ^^^ is one more than the highest number in the list).
__SYSCALL(__NR_mysyscall, sys_mysyscall)
```

Alternatively, you can plan to call your syscalls by number (for example, `syscall(123, param1, param2);`), and omit the `__SYSCALL` macro above.

### Implement the System Calls 

The default logic for `myreceive` is to block until a message is received.  You can add the task to the message queue wait list on `myreceive` if no message is available, and release a waiting process (if there is one) when calling `mysend`.  Here, we describe the implementation of your new syscalls in detail.

#### Copying Between Userspace and Kernel Space

Before we begin, note that the `mysend` and `myreceive` `buf` pointers are addresses that exist in user-space, not in kernel space!  The `__user` tags in the function prototypes indicate that the pointer is to a userspace address, and must be brought to/from the kernel using `copy_to_user` and `copy_from_user`.  You can [`kmalloc`](https://litux.nl/mirror/kerneldevelopment/0672327201/ch11lev1sec4.html) space in kernel memory to copy data between userspace virtual addresses and physical addresses for access by the kernel.  You can then put that kernel physical pointer onto the message queue when you send, and move that data from this kernel message queue back to user space on receive.  Read [this article](https://web.archive.org/web/20220705071626/https://wiki.tldp.org/static/kernel_user_space_howto.html#Implementation-8) for details on how to use these functions, or see the example below taken from that article.  **Note that this is a model template from which you can write your two system calls, but it is intended to demonstrate the `copy_to_user` (and, analogously, the `copy_from_user`) functions.  It is not an exact copy of the code you will write.** 

```c
// From: https://web.archive.org/web/20220705071626/https://wiki.tldp.org/static/kernel_user_space_howto.html#Implementation-8
// GNU Free Documentation License

#include <linux/linkage.h>
#include <asm/uaccess.h>
asmlinkage long sys_mysyscall(char __user *buf, int len)
{
    char msg [200]; // I'd malloc this and put the pointer in a task_struct queue for persistence!
    if(strlen_user(buf) > 200)
        return -EINVAL;
    copy_from_user(msg, buf, strlen_user(buf)); // copy the data to a kernel buffer
    printk("mysyscall: %s\n", msg);
    copy_to_user(buf, "hello world", strlen("hello world")+1); // put "hello world" back into their user buffer
    return strlen("hello world")+1;
}      
```

#### Implementing `mysend`

1. `kmalloc` a message structure to be added to some process' task_struct.  This is kernel memory, so you will pass `GFP_KERNEL` as the second parameter to `kmalloc`.  Don't roget to malloc enough room to fill the `char* msg` inside the message struct as well.  Set the other fields of the message.  

2. Find the `task_struct` corresponding to your target `pid`, and use `list_add_tail` to pass the address of the `list_head` in your struct and the address of the `list_head` in the target process message queue (in their `task_struct`).  

3. Finally, use `wake_up_interruptible` with the address of the `wait_queue_head_t` from the target process' message queue (in their `task_struct`) to wake up a process (if one exists) that may be waiting on your message.

#### Implementing `myreceive`

1. Begin by waiting for a message using `wait_event_interruptible`.  This function takes a `wait_queue_head_t`, and a condition to wait upon.  In this case, the condition is to wait until the list is not empty.  You can use the `!list_empty` function, which takes a `list_head`.  Take these from the current process.  

2. Iterate over the list using `list_for_each_entry_safe`, which is a macro that expands to a `for` loop, and takes as parameters two pointers to your `message` struct (the first one is the one you will use, and the second one is for temporary use by the macro), the address of your `list_head` message queue, and the word `list`.  

3. If there is a message on the linked list, copy its contents to your userspace using `copy_to_user` (which takes the `__user buf` you are passed via the syscall, the kernel buffer you are copying, and the number of bytes to copy (which you kept in your `message` structure during `mysend`!).  

4. Finally, use `list_del` to remove the item from the list (this takes the address of the `list_head` of the message structure you're removing).  

Once a message is found, your syscall has finished and you can break out of the loop.  
    
#### Thread-safe linked list operations

Manipulating kernel linked lists may not be thread-safe.  You can use `rcu_read_lock()` and `rcu_read_unlock()` to get atomic access to those structures.  Try to use these only when necessary (i.e., not for the entire function!).  `list_for_each_safe` is thread-safe by itself.
    
#### Don't forget to be robust

If you call `kmalloc`, check that the return value is not `NULL`.  If any call returns an error state like `0` or `-1` as appropriate for the call, clean up your memory with `kfree` and exit gracefully by returning a negative number as well.  Either way, be sure to `kfree` everything you `kmalloc` when you are able to do so.

### Build Wrapper Functions and a User Test Program

As in the [System Calls project](SyscallProcess), do not scatter raw `syscall(...)` calls through your test code. Write a small **wrapper function library** so your **user test program** reads like ordinary C. Real IPC libraries do exactly this - `msgsnd`/`msgrcv` are wrapper functions over syscalls.

```c
/* mailbox.h */
#ifndef MAILBOX_H
#define MAILBOX_H
#include <sys/types.h>
long mailbox_send(pid_t pid, size_t n, const char *buf);
long mailbox_receive(size_t n, char *buf);
#endif
```

```c
/* mailbox.c */
#include <unistd.h>
#include <sys/syscall.h>
#include "mailbox.h"

/* Replace the numbers with the syscall numbers you registered in unistd.h */
long mailbox_send(pid_t pid, size_t n, const char *buf) { return syscall(288, pid, n, buf); }
long mailbox_receive(size_t n, char *buf)               { return syscall(289, n, buf); }
```

Now write a **user test program** that `fork`s a child and uses the wrapper functions:

1. Write a user test program that `fork`s a child.
2. The child creates a buffer and calls `mailbox_receive(...)` with that buffer, prints the message it receives, and `exit`s.
3. The parent calls `mailbox_send(...)` to send a message to the child by its `pid`, then `wait`s for the child before terminating.

Compile the wrapper library together with your test program:

```
gcc -o testmailbox testmailbox.c mailbox.c
```

## Getting Started

1. Boot your custom kernel (see [Booting a Custom Linux Kernel](BootingCustomKernel)) and make sure the tutorial `mygetpid` syscall from the [System Calls project](SyscallProcess) works. That confirms your build/register/boot loop is sound before you add the more complex mailbox syscalls.
2. Add the `mymessage` and `message_queue` structures to `sched.h`, then initialize the queue in `do_fork` and rebuild. Boot and confirm the kernel still runs normally - this checkpoint catches struct/initialization mistakes early.
3. Implement `mysend` first and verify (with a `printk`) that a message lands on the target's queue. **Expected checkpoint output:** a `dmesg` line showing the sender pid and message each time you send.
4. Implement `myreceive` and test the full `fork` parent/child round-trip. **Expected output:** the child prints exactly the message the parent sent.

## Common Pitfalls

- **Holding a spinlock across `copy_to_user` or `kmalloc(..., GFP_KERNEL)`.** Both can sleep; do the pointer surgery inside the lock and the copying/allocation outside it. See [kernel locking](../KernelDataStructures#part-2-kernel-locking).
- **Forgetting to `INIT_LIST_HEAD`** the queue in `do_fork`, so the first `list_add_tail` dereferences garbage.
- **`kfree`ing the wrong pointer** - free the `mymessage`, and remember to also free its `msg` buffer.
- **Waking the receiver inside the lock.** Call `wake_up_interruptible` after unlocking.
- **Copying past the buffer.** Copy only the `size` you stored during `mysend`, never more than `n`.

## Makefile Requirements

Include a `Makefile` that builds your user-space wrapper library and test program. It must support the following standard targets:

| Target       | What it must do                                                                     |
| ------------ | ----------------------------------------------------------------------------------- |
| `make`       | Compile `mailbox.c` together with your user test program(s), with no errors.        |
| `make run`   | Build if needed and launch the parent/child mailbox demo.                            |
| `make test`  | Build if needed and run your test cases, printing observable pass/fail output.       |
| `make clean` | Remove all executables, object files, and core dumps so a fresh `make` starts clean. |

## What to Turn In

Make one Canvas submission for this assignment. You work on your own unless the page says otherwise.

1. A single zip file (name it clearly), with the files below at one level (no extra enclosing folders):
   - One patch file of your kernel changes (made with `diff` or `git diff`, as in the booting project), not the whole kernel tree
   - The user-space wrapper library (`mailbox.c` and its header) and your test program or programs
   - `Makefile` with the targets in the Makefile Requirements table above
   - `README` that says how to build and run and what output to expect
2. Where this page names a file, use that exact name. Otherwise name files clearly and use the same convention throughout.
3. Leave out build output and compiled files (object files, executables, core dumps), editor and OS files such as `.DS_Store` and `*.swp`, old copies, and large data files. If you submit a GitHub repository instead of a zip, add a `.gitignore` for these files.
4. Do not include the kernel tree or the disk image.

## Glossary

- **Interprocess communication (IPC)** - mechanisms that let separate processes exchange data; here, a mailbox.
- **Wrapper function** - a user-space function (e.g., `mailbox_send`) that hides a syscall number behind a friendly signature by calling `syscall()`.
- **User test program** - a user-space program that calls your wrapper functions to exercise the mailbox syscalls.
- **`wait_queue_head_t`** - a kernel structure a task blocks on until an event (a message arriving) wakes it.
- **`copy_to_user` / `copy_from_user`** - the only safe way to move bytes across the user/kernel memory boundary.
- **Intrusive linked list** - the kernel's `struct list_head`, embedded inside your `mymessage`; see the [reference](../KernelDataStructures).
- **Blocking call** - a call that puts the caller to sleep until its condition is satisfied (here, `myreceive` until a message arrives).
