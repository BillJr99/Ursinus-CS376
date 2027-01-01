---
layout: assignment
permalink: Labs/Shell
title: "CS376: Operating Systems - Shell"

info:
  coursenum: CS376
  purpose: "Use the UNIX shell, then write your own in C. You practice fork, exec, wait, signals and redirection, the calls behind every command you type."
  points: 100
  goals:
    - To use an editor in the non-graphical Unix environment.
    - To execute standard Unix commands.
    - Understand process creation and control in a Unix-like environment.
    - Gain experience with signal handling and inter-process communication.
    - Develop a deeper understanding of system calls like fork(), exec(), and waitpid().

  rubric:
    - weight: 12
      description: 'Part 1: UNIX commands (find, chmod, sed, pipes, ps)'
      preemerging: "Few or none of the commands are given."
      beginning: "About half of the commands are present and right."
      progressing: "Most commands are present and right, with two or three wrong or missing."
      proficient: 'Every requested command is written and shown working: find files, find directories, chmod 600 on files and 755 on directories, sed foo to bar, ls piped to sort, du piped to a numeric sort, ls piped to wc, and ps with grep and cut for your pids.'
    - weight: 3
      description: 'Part 2: vimtutor completed'
      preemerging: "vimtutor is not mentioned."
      beginning: "vimtutor is mentioned as started or planned."
      progressing: "The README says you did vimtutor, without any detail."
      proficient: "Your README says you completed vimtutor and names one thing you learned."
    - weight: 6
      description: "Shell prompt and main loop"
      preemerging: "There is no loop."
      beginning: "The prompt prints, but the shell runs only one command."
      progressing: "The loop works, but an empty line or end of input breaks it."
      proficient: "The shell prints a prompt, reads a line, runs it, and loops until end of input or exit, handling an empty line without error."
    - weight: 12
      description: 'Command execution: fork, execvp, wait with arguments'
      preemerging: "Commands do not run."
      beginning: "Commands without arguments run."
      progressing: "Commands with arguments run, but a failed exec leaves a second shell running."
      proficient: "A child is forked, execvp runs the command with its arguments (for example ls -l /home), the parent waits for it, and a failed exec prints an error and exits the child."
    - weight: 10
      description: 'Input and output redirection: < and >'
      preemerging: "Redirection is not implemented."
      beginning: "Redirection is parsed, but the files are not connected to the command."
      progressing: "Output redirection works, but input redirection fails or the reverse."
      proficient: 'cat < input.txt > output.txt works: the shell opens the files, duplicates them onto standard input and output in the child, and the right content is read and written.'
    - weight: 8
      description: 'SIGINT handling: forward Ctrl+C to the foreground process'
      preemerging: "Ctrl+C ends the shell."
      beginning: "Ctrl+C is caught, but the foreground process is not signaled."
      progressing: "Ctrl+C is caught and forwarded, but the shell misbehaves when no child is running."
      proficient: "Ctrl+C does not end the shell; it is sent to the running foreground process with kill, and does nothing when no process is running."
    - weight: 10
      description: "SIGCHLD handling and reaping with waitpid"
      preemerging: "SIGCHLD is not handled."
      beginning: "waitpid is called once, so zombies remain after several commands."
      progressing: "Children are reaped, but the signal forwarding step is missing."
      proficient: "A SIGCHLD handler forwards the signal as the page asks and loops on waitpid so no zombie children remain."
    - weight: 6
      description: 'Makefile: make, make run, make test, make clean'
      preemerging: "No Makefile is submitted."
      beginning: "One or two targets work; the others are missing or fail."
      progressing: "Three of the four targets work as described."
      proficient: "All four targets work as the Makefile Requirements table says, and make test runs your shell with input redirected from a file of sample commands and prints the output."
    - weight: 5
      description: "Test script of sample commands"
      preemerging: "No sample commands file is included."
      beginning: "A sample file exists with one or two cases."
      progressing: "A sample file covers three of those four."
      proficient: "A sample commands file covers a plain command, one with arguments, redirection, and Ctrl+C or a child exit, and make test uses it."
    - weight: 5
      description: "Submitted on time"
      preemerging: "Submitted after the deliverable closed (more than 10 days late, or in finals week), or never submitted."
      beginning: "Submitted 4 to 10 days after the due date, so the late penalty of 10% per day is 40% or more."
      progressing: "Submitted 1 to 3 days after the due date, so a late penalty of 10% to 30% applies."
      proficient: "Submitted on or before the due date and time, with no late penalty."
    - weight: 4
      description: "Submission logistics"
      preemerging: "Nothing usable reaches Canvas, or the submission cannot be opened."
      beginning: 'Several directions are not followed: for example the wrong file type, work split across repeated or separate submissions, or the shell source, the Makefile, the Part 1 commands or the report missing from the submission.'
      progressing: "One submission in the right place, with one small slip, such as a file that needs renaming or a link that does not open."
      proficient: "One Canvas submission in the format the assignment asks for (a zip with the .c file(s), the Makefile, the sample commands file, the Part 1 command list and the README or report); every file and link opens on the first try."
    - weight: 6
      description: "Documentation"
      preemerging: "No README or report, and almost no comments in the code."
      beginning: "The documentation is thin: it restates the code or leaves out how to build and run it."
      progressing: "The documentation covers the main parts and how to build and run, with one gap or unclear passage."
      proficient: "Complete and clear: a README or report that lists the Part 1 commands, explains how the shell handles processes, redirection and the two signals, and says how to build and run, plus comments in the code. It explains what each part does and why."
    - weight: 4
      description: "All required files included"
      preemerging: "Half or more of the required items are missing or will not open."
      beginning: "One or two required items are missing or will not open."
      progressing: "Every required item is present, but one is incomplete, for example an empty section or an unfinished file."
      proficient: 'Every required item is present, complete and opens: the shell source, Makefile, sample commands file, Part 1 commands and the report.'
    - weight: 3
      description: "Nothing extraneous"
      preemerging: 'The real files are buried in clutter: build output, compiled binaries, virtual environments, large data or old copies.'
      beginning: "Several unneeded items are included, such as object files, core dumps, editor or OS files (.DS_Store, *.swp) or duplicate copies."
      progressing: "One or two stray items are included, for example one compiled binary or a backup file."
      proficient: 'Only the required files are included: no build output, compiled files, core dumps, editor or OS files, duplicate or old copies, large data files, or secrets.'
    - weight: 3
      description: "Organization"
      preemerging: "Files are dumped without structure, or one file mixes unrelated work so a reader cannot find anything."
      beginning: 'A structure exists but is inconsistent: the shell code is hard to follow, or indentation and formatting change from file to file.'
      progressing: "The layout is clear, with one inconsistency in order, indentation or file placement."
      proficient: "Prompt loop, parsing, execution, redirection and signal handlers are separate functions in a logical order; order, indentation and formatting are consistent, and a reader finds each part without asking."
    - weight: 3
      description: "Naming"
      preemerging: "Names are cryptic or misleading (for example a.out, test1, x1, final2), with no convention you can follow."
      beginning: "Many names are unclear, or the convention changes from file to file, and some are cryptic single letters."
      progressing: "Names are descriptive and mostly consistent, with a few exceptions."
      proficient: "Any names the assignment specifies are used exactly; every other name is descriptive and follows one reasonable convention of your choosing, applied consistently, and any commits have meaningful messages."

  readings:
    - rlink: "../files/lectures/shellipc.pptx"
      rtitle: "Notes on IPC and the Shell"
      
tags:
  - shell

---

> **Core Concepts.** Writing a shell shows what happens every time you type a command: the shell forks, loads a program into the child, and waits for it to finish. These are the same process ideas you use in the kernel [System Calls project](../Projects/SyscallProcess). You also practice signals and the shell as the user's interface to the kernel.

## What to Do

There are three parts: commands to type, an editor tutorial, and a shell you write in C. Work alone. Plan on ten to twelve hours, most of it in Part 3.

### Part 1: Exploring the UNIX Shell

Make a folder in your home directory and fill it with files of any names and contents. Give them different permissions and make a few subfolders. Then write one command for each of these, and record the commands:

1. Find all files, including those in subfolders, and not the directories.
2. Find all directories, including subdirectories.
3. Change the permissions of all files to 600.
4. Change the permissions of all directories to 755.
5. Replace every "foo" in a file with "bar".
6. Use a pipe to join `ls` and `sort` and list your files alphabetically.
7. Use a pipe with `du` and `sort` to list the files in your home directory from smallest to largest. Sort the sizes as numbers, not as text.
8. Use a pipe with `ls` and `wc` to count the files in the current folder.
9. `ps -auxw` lists every process of every user. Use `grep` and `cut` with it to print the pid of every process your user is running.

### Part 2: The vim Editor

Run `vimtutor` and finish it. It teaches you to edit files from the console, with no graphical editor.

### Part 3: Write a Shell

You write a simple shell in C. It runs commands with options, redirects standard input and output, and handles the signals `SIGINT` and `SIGCHLD`. Pipes are not required. After it starts a command, the shell waits for that command to finish before it prints the prompt again. Running commands in the background is optional.

It must do three things:

1. Show a prompt and wait for input.
2. Run commands with arguments, such as `ls -l /home`.
3. Redirect input and output, such as `cat < input.txt > output.txt`.

It must also handle two signals:

1. `SIGINT` (Ctrl+C) must not end the shell. The shell sends it on to the foreground process, if there is one.
2. When a child ends, the shell gets `SIGCHLD`. Reap the children with `waitpid()` in a loop.

Build it in the steps below. Test after each step.

#### Step 1: The Loop and the Prompt

The heart of a shell is a loop. It prints a prompt, reads a line, and runs it. Here is the structure. Reuse the `tokenize` function from the [File I/O assignment](../Assignments/FileIO) to fill `args`:

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1024 // Maximum length of a command
#define MAX_ARGS 16 // Maximum number of command line arguments

void strip(char* s) {
  for(int i = 0; i < strlen(s); i++) { 
      if(s[i] == '\n' || s[i] == '\r') { // end a string when the newline character is found
          s[i] = '\0';
       }
  }
}

int main() {
    char cmd[MAX_LINE];
    char **args; // Command arguments
    int should_run = 1; // Flag to determine when to exit the program

    while (should_run) {
        printf("osh> "); // Display a prompt
        fflush(stdout);

        if (fgets(cmd, MAX_LINE, stdin) == NULL) {
            perror("fgets failed");
            exit(EXIT_FAILURE);
        }

        strip(cmd); // remove the newline character at the end of the command line input

        // Parse the command and its arguments from cmd
        // (Parsing logic / tokenizing goes here)
        // Hint: create/paste the tokenize function and call it so that the args array contains the individual words of the cmd line

        if (strcmp(args[0], "exit") == 0) { 
            // If the user typed in a built-in exit command, quit the shell
            should_run = 0; // Exit the loop
        } else {
            // Execute the command (Steps 2-4)
        }
    }

    return 0;
}
```

#### Step 2: Fork and Execute

Create a child with `fork()`. The child calls `execvp()` to run the command. The parent waits for the child with `waitpid()`:

```c
#include <sys/wait.h>
#include <unistd.h>

// Inside the loop, after parsing the command:
if (should_run) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (pid == 0) {
        // Child process
        if (execvp(args[0], args) < 0) {
            perror("Execvp failed");
            exit(EXIT_FAILURE);
        }
    } else {
        // Parent process
        int status;
        waitpid(pid, &status, 0); // wait on the child we just created
    }
}
```

Compile it and try it. Type the full path of a command, such as `/usr/bin/ls -lt` (on a Mac, `/bin/ls`), because your shell does not search for commands the way `bash` does. That is fine.

#### Step 3: Reap Children with SIGCHLD

When a child ends, it stays as a zombie until someone waits for it. A `SIGCHLD` handler reaps it:

```c
#include <signal.h>
#include <sys/wait.h>

void sigchld_handler(int signum) {
    // Wait for all children without blocking
    while (waitpid((pid_t)(-1), 0, WNOHANG) > 0) {}
}

int main() {
    // Set up the signal handler
    signal(SIGCHLD, sigchld_handler);
    
    // Main loop and other logic...

    return 0;
}
```

Passing `-1` makes `waitpid` wait for any child. `WNOHANG` makes it return at once when there is none. The loop is there because one signal can stand for several finished children.

Record the foreground child. In the loop, when you start a foreground command, set a global `foreground_pid` to its pid, and set it back to `0` when it ends. A global lets the signal handlers see it.

Optional: background commands. If the last token is `&`, remove it and do not wait for that child in the parent. Return to the prompt right away and let the handler reap it. Test with `ls &`, then run `ps` and check that no zombie `ls` is left.

#### Step 4: SIGINT

Catch `SIGINT` and forward it to the foreground process with `kill`, so Ctrl+C does not end the shell. Add `#include <signal.h>` for `kill` and `SIGINT`. Declare `pid_t foreground_pid;` at file scope as part of the Step 3 bookkeeping; this handler reads that global.

```c
#include <signal.h>

void sigint_handler(int signum) {
    // If there is a foreground process, send it SIGINT
    if (foreground_pid > 0) {
        kill(foreground_pid, SIGINT);
    }
}

int main() {
    signal(SIGINT, sigint_handler);

    // Main loop and other logic...

    return 0;
}
```

Test it by running `find /` and pressing Control-C. The `find` should stop at once, and your shell should keep running.

#### Step 5: Redirection

Look through the tokens for `<` and `>`. Take out the symbol and the file name that follows it. Put the code below in the child, just before `execvp()`. `dup2()` replaces standard input or output with the file:

```c
// Inside the child process, before execvp():
int in, out;
if (need_input_redirection) {
    in = open(input_file, O_RDONLY);
    if (in < 0) {
        perror("Opening input file failed");
        exit(EXIT_FAILURE);
    }
    dup2(in, STDIN_FILENO); // replace stdin with the file
    close(in);
}

if (need_output_redirection) {
    out = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0600);
    if (out < 0) {
        perror("Opening output file failed");
        exit(EXIT_FAILURE);
    }
    dup2(out, STDOUT_FILENO); // replace stdout with the file
    close(out);
}
```

Test with `ls > output.txt` and then `wc < output.txt`. The second command counts the lines, words and characters of the file the first one made.

### Makefile and Tests

Every target below must exist. Test your shell by running it with its input redirected from a file of sample commands, which is a shell script.

| Target | What it does |
| --- | --- |
| `make` | Compiles your shell with no errors. |
| `make run` | Builds if needed and starts your shell. |
| `make test` | Builds if needed and runs your shell with input from the sample commands file, printing the output. |
| `make clean` | Removes executables, object files and core dumps. |

## What to Turn In

Make one Canvas submission. You work on your own.

1. One zip file with these at the top level:
   - Your shell source (`.c` files).
   - `Makefile` with the targets above.
   - The sample commands file that `make test` feeds to your shell.
   - The list of Part 1 commands you ran.
   - `README` that explains how your shell handles processes, redirection and the two signals, and how to build and run it.
2. Use the exact names this page gives. Name everything else clearly and the same way throughout.
3. Leave out compiled files, core dumps, editor and OS files (`.DS_Store`, `*.swp`), old copies and large data files. If you submit a GitHub repository, add a `.gitignore` for them.

## How It Is Graded

The rubric at the bottom of this page has one row for Part 1, Part 2, each part of the shell, the Makefile and the test script, then rows for turning it in on time, documenting it, including every file, leaving out extras, organization and naming. Read the Proficient column before you submit.

## Self-Check

- Every Part 1 command works on your own test folder.
- `ls -l /home` runs, and `ls > output.txt` then `wc < output.txt` give a sensible count.
- Ctrl+C stops a running `find /` and leaves your shell at its prompt.
- After a command ends, `ps` shows no zombie.
- `make test` runs the sample commands without your typing anything.
- `make clean` leaves only your source files.
