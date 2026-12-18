---
layout: assignment
permalink: Projects/Mailbox
title: "CS376: Operating Systems - Interprocess Communication via a Mailbox"

info:
  coursenum: CS376
  purpose: "Add a mailbox to the Linux kernel so two processes can send and receive messages. You practice system calls, kernel lists, wait queues and the user/kernel boundary."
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
      preemerging: "No README, and almost no comments in the code."
      beginning: "The documentation is thin: it restates the code or leaves out how to build and run it."
      progressing: "The documentation covers the main parts and how to build and run, with one gap or unclear passage."
      proficient: "Complete and clear: a README that says how to apply the patch, build, boot and run the test, plus comments on each kernel change, especially locking and user-space copies. It explains what each part does and why."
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

> **Core Concepts.** This project practices interprocess communication, the user/kernel memory boundary, blocking and waking processes, and kernel lists and locking. Read the [Kernel Linked Lists, Locking, and File Data Structures](../KernelDataStructures) reference first. It uses this mailbox as its worked example of `struct list_head`, `container_of` and the spinlock-versus-mutex choice.

## What to Do

You add a mailbox to the kernel. A process can `send` a message to another process by pid, and `receive` blocks until a message arrives. Work alone. Plan on ten to twelve hours. Build it in the order below, and boot after each step.

There is no barrier in this project. Each send and receive pair stands on its own. The one synchronization requirement is that `myreceive` blocks until a message arrives. Optionally, `mysend` blocks until its message is received.

The two calls are:

```c
asmlinkage void sys_mysend(pid_t pid, int n, const char __user *buf);
asmlinkage long sys_myreceive(int n, char __user *buf);
```

`pid` is the process to send to. To find its `task_struct`, write a helper that walks the process list:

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

### Step 0: Check Your Setup

Boot your custom kernel (see [Booting a Custom Linux Kernel](BootingCustomKernel)). Make sure the `mygetpid` call from the [System Calls project](SyscallProcess) works. That proves your build, register and boot loop is sound before you add something harder.

### Step 1: Define the Message and the Queue

In `sched.h`, define a message structure and a queue to hold a process's messages. The message holds the sender's `pid_t`, the `size_t` size and a `char*` to the text. Add a `struct list_head` to it. The queue holds a `struct list_head` and a `wait_queue_head_t` to block on in `myreceive`:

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

Add a pointer to your `struct message_queue`, called `msg_queue`, to `struct task_struct`. It can go anywhere in the structure. In `do_fork`, after `copy_process` returns `p`, and inside the check `if(!IS_ERR(p))`, initialize it:

```c
// These statements assume you've named your variables as we have above; adjust as needed
p->msg_queue = kmalloc(sizeof(struct message_queue), GFP_KERNEL);
INIT_LIST_HEAD(&(p->msg_queue->messages));
init_waitqueue_head(&(p->msg_queue->wait));
```

Rebuild and boot. The kernel should run normally. This catches structure and initialization mistakes early.

### Step 2: Register the System Calls

Add your two calls to the syscall table as in the earlier project. Copy the prototypes to `include/linux/syscalls.h`. Add `.long sys_mysyscall` for each call to `arch/i386/kernel/syscall_table.S`. To call them by name, add this to `include/asm-x86_64/unistd.h` for each:

```c
#define __NR_mysyscall ^^^ //(where ^^^ is one more than the highest number in the list).
__SYSCALL(__NR_mysyscall, sys_mysyscall)
```

Or call them by number, such as `syscall(123, param1, param2);`, and leave out the `__SYSCALL` line.

### Step 3: Copy Between User Space and Kernel Space

The `buf` pointers are addresses in user space. The `__user` tag says so. You must move bytes with `copy_to_user` and `copy_from_user`. Use [`kmalloc`](https://litux.nl/mirror/kerneldevelopment/0672327201/ch11lev1sec4.html) to get kernel memory for the copy, and put that pointer on the message queue. Read [this article](https://web.archive.org/web/20220705071626/https://wiki.tldp.org/static/kernel_user_space_howto.html#Implementation-8) for details. The example below shows `copy_to_user` and `copy_from_user`. It is a template, not the code you will write:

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

### Step 4: Implement `mysend`

1. `kmalloc` a message structure with `GFP_KERNEL`. Allocate room for the text as well, and set the other fields.
2. Find the target `task_struct`. Use `list_add_tail` to add your message's `list_head` to the target's message queue.
3. Call `wake_up_interruptible` on the target's `wait_queue_head_t`, to wake a process that may be waiting.

Check it with a `printk`. `dmesg` should show the sender pid and the message each time you send.

### Step 5: Implement `myreceive`

1. Wait with `wait_event_interruptible`. It takes the wait queue and a condition. The condition is that the list is not empty, `!list_empty(...)`. Use the current process's queue.
2. Loop with `list_for_each_entry_safe`. It takes two pointers to your message structure (one you use, one for the macro), the address of the `list_head`, and the word `list`.
3. When you find a message, copy it to user space with `copy_to_user`. Use the `__user buf` from the call, the kernel buffer, and the size stored in `mysend`. Never copy more than `n` bytes.
4. Remove it with `list_del`, and stop the loop.

`myreceive` returns the number of bytes read, or `-1` on error. It accepts a `pid`, or `-1` for any process.

If you only get messages sent after `myreceive` has started, a message sent earlier is missed. To fix that:

1. Required: have `mysend` block until `myreceive` receives the message.
2. Extra credit, in addition to the first: let `mysend` queue the message and return, so a late `myreceive` finds it. Then `myreceive` returns `0` bytes when nothing is queued, rather than blocking. Use a parameter or a separate function to choose.

**Locking.** Kernel list operations may not be thread-safe. Use `rcu_read_lock()` and `rcu_read_unlock()` for atomic access, and only around the parts that need it. `list_for_each_safe` is already thread-safe.

**Be robust.** Check that every `kmalloc` returns non-`NULL`. If a call fails, `kfree` what you allocated and return a negative number. `kfree` everything you `kmalloc` when you are done with it.

### Step 6: Wrapper Library and Test Program

As in the System Calls project, put the raw `syscall(...)` calls in a small wrapper library so your test code reads like ordinary C. Real libraries do the same: `msgsnd` and `msgrcv` wrap syscalls.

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

Write a test program that uses the wrappers:

1. `fork` a child.
2. The child makes a buffer, calls `mailbox_receive(...)`, prints the message it gets and exits.
3. The parent calls `mailbox_send(...)` with the child's pid, then `wait`s for the child.

Compile it with the wrapper:

```
gcc -o testmailbox testmailbox.c mailbox.c
```

The child should print exactly the message the parent sent.

### Common Mistakes

- Holding a spinlock across `copy_to_user` or `kmalloc(..., GFP_KERNEL)`. Both can sleep. Do the pointer changes inside the lock, and the copying and allocating outside it. See [kernel locking](../KernelDataStructures#part-2-kernel-locking).
- Forgetting `INIT_LIST_HEAD` in `do_fork`, so the first `list_add_tail` touches garbage.
- Freeing the wrong pointer. Free the `mymessage`, and also its `msg` buffer.
- Waking the receiver while holding the lock. Call `wake_up_interruptible` after you unlock.

### Makefile

Build your wrapper library and test program. Every target below must exist.

| Target | What it does |
| --- | --- |
| `make` | Compiles `mailbox.c` with your test program or programs, with no errors. |
| `make run` | Builds if needed and runs the parent and child demo. |
| `make test` | Builds if needed and runs your tests, printing pass or fail. |
| `make clean` | Removes executables, object files and core dumps. |

## What to Turn In

Make one Canvas submission. You work on your own.

1. One zip file with these at the top level:
   - One patch file of your kernel changes, made with `diff` or `git diff` as in the booting project. Do not include the whole kernel tree.
   - The wrapper library (`mailbox.c` and its header) and your test program or programs.
   - `Makefile` with the targets above.
   - `README` that says how to build and run and what output to expect.
2. Use the exact names this page gives. Name everything else clearly and the same way throughout.
3. Leave out compiled files, core dumps, editor and OS files (`.DS_Store`, `*.swp`), old copies and large data files. If you submit a GitHub repository, add a `.gitignore` for them.
4. Do not include the kernel tree or the disk image.

## How It Is Graded

The rubric at the bottom of this page has one row for each step above, then rows for turning it in on time, documenting it, including every file, leaving out extras, organization and naming. Read the Proficient column before you submit.

## Self-Check

- The kernel boots with your structures in place.
- `dmesg` shows the sender pid and message on each send.
- The child prints exactly what the parent sent.
- `myreceive` blocks when no message is there, and wakes when one arrives.
- Every `kmalloc` has a matching `kfree`.

## Glossary

- **Interprocess communication (IPC):** ways for separate processes to exchange data. Here it is a mailbox.
- **Wrapper function:** a user-space function such as `mailbox_send` that hides a syscall number behind a friendly signature.
- **`wait_queue_head_t`:** a kernel structure a task sleeps on until an event, here a message, wakes it.
- **`copy_to_user` and `copy_from_user`:** the safe way to move bytes across the user/kernel boundary.
- **Intrusive linked list:** the kernel's `struct list_head`, placed inside your `mymessage`. See the [reference](../KernelDataStructures).
- **Blocking call:** a call that sleeps until its condition holds. Here, `myreceive` waits for a message.
