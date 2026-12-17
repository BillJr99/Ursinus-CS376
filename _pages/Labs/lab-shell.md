---
layout: assignment
permalink: Labs/Shell
title: "CS376: Operating Systems - Shell"

info:
  coursenum: CS376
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
      preemerging: "No README or report, and the code has almost no comments."
      beginning: 'The documentation is present but thin: it restates the code or leaves out how to build and run it (expected: a README or report that lists the Part 1 commands, explains how the shell handles processes, redirection and the two signals, and says how to build and run, plus comments in the code).'
      progressing: 'Documentation covers the main parts and how to build and run, with one gap or unclear passage (expected: a README or report that lists the Part 1 commands, explains how the shell handles processes, redirection and the two signals, and says how to build and run, plus comments in the code).'
      proficient: 'Complete and clear: a README or report that lists the Part 1 commands, explains how the shell handles processes, redirection and the two signals, and says how to build and run, plus comments in the code. It says what each part does and why, how to build and run, and what output to expect.'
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
      preemerging: "Names ignore the assignment and the style guide (for example a.out, test1, x1, final2)."
      beginning: "Many names are unclear or ignore what the assignment asks for (the prompt, function and variable names are descriptive, such as foreground_pid for the running child), and some are cryptic single letters."
      progressing: "Names follow the assignment and are descriptive, with a few exceptions."
      proficient: "Names follow the assignment exactly (the prompt, function and variable names are descriptive, such as foreground_pid for the running child), identifiers are descriptive and in one consistent style, and any commits have meaningful messages."

  readings:
    - rlink: "../files/lectures/shellipc.pptx"
      rtitle: "Notes on IPC and the Shell"
      
tags:
  - shell

---

> **Core Concepts - why this matters.** This lab reinforces the essential OS topics of *processes and process creation* (`fork`/`exec`/`wait`), *signals*, and *the shell as the user's interface to the kernel*. Writing your own shell demystifies what happens every time you type a command: a process is forked, a program is loaded into it, and the parent waits for it to finish. These are the same process-management ideas you manipulate directly in the kernel [System Calls project](../Projects/SyscallProcess).

## Part 1: Exploring the UNIX Shell

- Create a subfolder in your home directory and populate it with a number of files (their names and contents do not matter).  Give them different file permissions (they don't matter -- just mix them up).  Make some directories as well.  

- Within this subdirectory:

  - Write a UNIX command to find all files that are files (that is, not directories -- and even files that are in subdirectories)
  - Write a UNIX command to find all directories (even subdirectories)
  - Write a UNIX command to change file permissions on all files to 600
  - Write a UNIX command to change all file permissions on all directories to 755

- Write a UNIX command to replace all instances of the word "foo" in a file with "bar"

- Use the UNIX pipe to connect the ls command and the sort command to print all of your files in alphabetical order.

- Use the UNIX pipe with the du and sort commands to list all files in your home directory, sorted from smallest file to largest file.  Be careful not to sort the sizes "alphabetically" but rather "numerically."

- Use the UNIX pipe with the ls and wc commands to print the number of files in your current working directory.

- The command `ps -auxw` prints all processes being executed by all users.  Use the `grep` and `cut` commands in conjunction with the `ps` command to print the `pid` number of all processes being executed by your user ID.

## Part 2: The vim Editor

Run and complete the `vimtutor` program to learn how to edit files through your console without a GUI.

## Part 3: Shell Architecture

You will create a simple shell program in C that allows the user to execute commands with options and redirect standard input/output. Your shell will need to handle signals appropriately, specifically `SIGINT` and `SIGCHLD`.  You do not need to support running processes in the background; after a command execution, your shell should wait until the child process has finished before returning to the prompt.

### Fundamental Elements

#### Basic Shell Functionality
1. **Prompt**: The shell should display a prompt and wait for user input.
2. **Command Execution**: Your shell should allow the user to run commands with arguments. For example, `ls -l /home`.
3. **Input/Output Redirection**: Implement redirection of standard input and standard output. For instance, `cat < input.txt > output.txt`.  You do not need to support pipes.

#### Signal Handling
1. **SIGINT Handling**: Your shell should catch the `SIGINT` signal (Ctrl+C). It should not terminate the shell but should forward the `SIGINT` signal to the currently running foreground process, if there is one.
2. **SIGCHLD Handling**: When a child process terminates, `SIGCHLD` will be sent to your shell. Your shell should forward `SIGCHLD` to the currently running process using `kill()`.
3. **Reaping Child Processes**: Use `waitpid()` in a loop to reap any child processes whenever `SIGCHLD` is received.

#### Makefile

Provide a makefile that builds and runs your shell.  Provide test cases by running your shell with standard input redirected from a file of sample commands (a shell script!).

Your `Makefile` must support the following standard targets:

| Target       | What it must do                                                                     |
| ------------ | ----------------------------------------------------------------------------------- |
| `make`       | Compile your shell with no errors.                                                   |
| `make run`   | Build if needed and launch your shell interactively.                                 |
| `make test`  | Build if needed and run your shell with standard input redirected from a file of sample commands, printing observable output. |
| `make clean` | Remove all executables, object files, and core dumps so a fresh `make` starts clean. |

### What to Do

#### Step 1: The Loop and The Prompt

The main component of a shell is its loop, where it continuously displays a prompt, waits for user input, and executes the specified command. Here is a basic structure:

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

#### Step 2: Forking and Executing Commands

To execute a command, the shell should create a child process using `fork()`. This child process will then call `execvp()` to execute the command. The parent process waits for the child's execution to complete using `wait()`.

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

This would be a good time to test your program.  If you compile and run your program, you can enter commands into your shell.  For example, on a Linux computer, you will see a prompt that says `osh>`, at which you can type commands like `/usr/bin/ls`, or commands with arguments like `/usr/bin/ls -lt`.  Note that you'll have to type the full path of your command because your shell doesn't have the functionality to look up your command path like `bash` does (and that's OK!).  On Mac, the `ls` program is located at `/bin/ls` and so you can use that path instead.  Either way, be sure to use the full path when typing out programs to run.

#### Step 3: Handling Background Processes and SIGCHLD

To allow executing commands in the background, we modify the shell to handle `SIGCHLD` signals. This involves setting up a signal handler that reaps child processes using `waitpid()`.

```c
#include <signal.h>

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

To actually run a process in the background, we will modify the `main` loop so that the parent does not call `wait` on the child immediately after `fork`ing it (since we will do this with `waitpid` when the child signals that it has terminated with the logic above).  Instead the parent can return to printing its prompt and proceeding as normal.

To do this, check if the last token in your input is the `&` character.  If it is, remove it from the list of tokens, and set a flag variable that indicates that the parent should not `waitpid` on the child like we did above.

Finally, in your main loop, when you start a process in the foreground, set `foreground_pid` to the pid of that child.  Be sure to set it back to `0` when that child terminates (which you'll know by checking the pid that is returned from your call to `wait`).  If you start a process in the background, do not set `foreground_pid`.  We will use this later to keep track of which process is the foreground process (because it should receive signals sent to the shell).  I recommend making this variable a global variable, so that these signal handler functions can access the variable.

`waitpid` can wait on any process, but one of its parameters is the pid of the child you want to wait on.  The parent can just pass the pid of the child to `waitpid` to make sure it waits only on that child.  In your SIGCHLD handler, you'll pass `-1` as the `pid`, which tells `waitpid` to wait on **any** child, because it will wait on any background processes to finish.  `waitpid` only waits on one process at a time, so to make sure it waits on all of them (if there are multiple background processes, which can happen if you run more than one command with an `&`), we put the `SIGCHLD` handler `waitpid` call in a loop.  We also pass a flag to that waitpid called `WNOHANG`, which tells it not to actually block while waiting, but rather just to return `0` when ithere are no more processes to wait on.

You can test this functionality with a command such as `ls &`.  When this command finishes, run the `ps` command and verify that you do not have a defunct or zombie `ls` process still running (as your shell should terminate it when it receives the `SIGCHLD` signal by calling `wait`).  

#### Step 4: SIGINT Handling

Your shell should catch `SIGINT` signals (`Ctrl+C`) and forward them to the foreground process, if any. This prevents the shell itself from being terminated by `SIGINT`.  Instead, it should forward the signal to the foreground process (if there is one) using the `kill` function.

```c
void sigint_handler(int signum) {
    // If there is a foreground process, send it SIGINT
    if (foreground_pid > 0) {
        kill(foreground_pid, SIGINT);
    }
}

int main() {
    signal(sigint, sigint_handler);

    // Main loop and other logic...

    return 0;
}
```

Test this step by running a long program such as `find /` and pressing `Control-C` to force it to quit.  Your shell should forward the `SIGINT` signal you sent from the keyboard to the `find` process and terminate it right away.

#### Step 5: Input/Output Redirection

To implement I/O redirection, you'll need to recognize the redirection symbols (`<`, `>`) in the command input, modify the file descriptors accordingly using `dup2()`, and then execute the command.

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

Remember to check for the need for redirection by checking your tokens for the `<` or `>` character, and parse the input and output file names from the command input. You will remove the `<` or `>` token and the next token from the command line argument list if you encounter them.  This redirection logic should be placed in the child process code, right before the call to `execvp()`.

Test this feature with commands such as `ls > output.txt` (which should create a file called `output.txt` with the contents of the output of the `ls` program), and `wc < output.txt` (which will read the `output.txt` file you just created and count the number of lines, words, and characters in the file).

## What to Turn In

Make one Canvas submission for this assignment. You work on your own unless the page says otherwise.

1. A single zip file named `shell-<lastname>.zip`, with the files below at one level (no extra enclosing folders):
   - Your shell source (`.c` files)
   - `Makefile` with the targets in the Makefile Requirements table above
   - The sample commands file that `make test` feeds to your shell
   - The list of Part 1 commands you ran
   - `README` or report that explains how your shell handles processes, redirection and the two signals, and how to build and run it
2. Name your files as this page directs. Where the page gives no name, use `shell-<lastname>`, for example `shell-mongan.zip`.
3. Leave out build output and compiled files (object files, executables, core dumps), editor and OS files such as `.DS_Store` and `*.swp`, old copies, and large data files. If you submit a GitHub repository instead of a zip, add a `.gitignore` for these files.
