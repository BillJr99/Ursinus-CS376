---
layout: assignment
permalink: Assignments/ShellScripting
title: "CS376: Operating Systems - Shell Scripting"

info:
  coursenum: CS376
  points: 100
  goals:
    - To use standard UNIX shell tools
    - To write a Bash shell script

  first_draft:
    description: "A short first draft, scored 1 to 3 in each category. Submit it by its due date and use the feedback in your final draft."
    rubric:
      - description: "Plan"
        one: "No plan yet."
        two: 'A plan with gaps: some steps, but not how you will test them.'
        three: 'A clear plan: the steps, the data you need, and how you will check it works.'
      - description: "Script starts and loops"
        one: "No script file, or it does not run."
        two: "A Bash script with a shebang runs, but it does not loop or does not read CPU usage."
        three: "The script runs in a while loop and prints a CPU usage value read with top."
      - description: "Comparison started"
        one: "No comparison yet."
        two: "A comparison is written but gives wrong results on decimal values."
        three: "The threshold comparison with bc is written and prints one of the two messages."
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
        two: 'Some comments or notes, but they restate the code or skip how to run it, or several names are unclear. Expected: comments on what is working and what is not, and cpu_monitor.sh and the variable names from the page.'
        three: 'Comments or notes explain what exists, what is missing, and how to run it, and names follow the assignment where it specifies them and are descriptive and consistent elsewhere. Expected: comments on what is working and what is not, and cpu_monitor.sh and the variable names from the page.'
      - description: "Files and organization"
        one: "Files are missing or dumped together with build output or old copies."
        two: 'The main files are present, with a few stray or misplaced items. Expected: cpu_monitor.sh and any notes.'
        three: 'Only the files needed for the draft are included, in a clear layout. Expected: cpu_monitor.sh and any notes.'
  rubric:
    - weight: 5
      description: 'Script file: cpu_monitor.sh with the #!/bin/bash line, made executable'
      preemerging: "No script file is submitted, or it is not a Bash script."
      beginning: "The script exists but only runs after edits, or is not executable and has no shebang."
      progressing: "The script runs, but the shebang is missing or wrong, or you must call bash by hand."
      proficient: 'The file is named cpu_monitor.sh, starts with #!/bin/bash, is executable (chmod a+x), and runs as ./cpu_monitor.sh.'
    - weight: 4
      description: 'Variables: previous_cpu_usage and threshold declared'
      preemerging: "Neither variable is declared; values are hard-coded throughout."
      beginning: "Only one of the two variables is declared, and the other value is typed inline."
      progressing: "Both variables exist, but the threshold is typed in more than one place."
      proficient: "previous_cpu_usage starts at 0 and threshold is a named variable (10 by default) that you can change in one place."
    - weight: 7
      description: 'Monitoring loop: while true with a sleep'
      preemerging: "There is no loop."
      beginning: "The script checks once, or loops without any sleep so it uses the CPU heavily."
      progressing: "The loop runs, but the sleep is missing or the loop ends after one pass in some cases."
      proficient: "A while true loop runs the check, then sleeps 10 seconds, and keeps running until stopped."
    - weight: 14
      description: 'Fetching CPU usage: top with grep and awk (your platform''s version)'
      preemerging: "CPU usage is hard-coded, random, or not read from the system."
      beginning: "top is called, but the value is not parsed into a single number, so the later comparison fails or is wrong."
      progressing: "The value comes from top and awk, but averages only some cores, or leaves a stray % sign or text that breaks the comparison."
      proficient: "current_cpu_usage is read with top, grep and awk (or the Mac version with sed) and averages user plus system over all cores; the printed value matches top on your machine."
    - weight: 14
      description: 'Comparing and alerting: bc comparison and warning message'
      preemerging: "There is no comparison, or the script always prints the same message."
      beginning: "A comparison exists, but it uses string or integer tests that fail on decimal values, or only one branch prints."
      progressing: "The comparison works for most values, but a message is missing the value or the threshold, or the wrong branch prints in a boundary case."
      proficient: "The if statement uses bc to test whether current exceeds previous plus threshold; the warning prints the current value and the threshold, and the else branch prints that usage is below the threshold."
    - weight: 5
      description: "Updating the previous value each pass"
      preemerging: "The previous value is never updated."
      beginning: "The previous value is updated only the first time."
      progressing: "The previous value is updated, but in the wrong place, so one pass compares against stale data."
      proficient: "previous_cpu_usage is set to current_cpu_usage at the end of every pass, and a run with a CPU spike triggers the warning once."
    - weight: 8
      description: 'Makefile: make, make run, make test, make clean'
      preemerging: "No Makefile is submitted."
      beginning: "One or two targets work; the others are missing or fail."
      progressing: "Three of the four targets work as described."
      proficient: "All four targets exist and do what the Makefile Requirements table says (make makes the script executable, run starts it, test runs a scenario with visible output, clean removes logs)."
    - weight: 5
      description: "make test scenario with observable output"
      preemerging: "make test is missing or does not run the script."
      beginning: "make test runs the script but prints nothing you can check, or never ends."
      progressing: "make test runs and prints output, but it exercises only one message."
      proficient: "make test runs the script against a scenario that triggers both the warning and the below-threshold message (for example by running a CPU-heavy command) and prints what it saw."
    - weight: 5
      description: "Submitted on time"
      preemerging: "Submitted after the deliverable closed (more than 10 days late, or in finals week), or never submitted."
      beginning: "Submitted 4 to 10 days after the due date, so the late penalty of 10% per day is 40% or more."
      progressing: "Submitted 1 to 3 days after the due date, so a late penalty of 10% to 30% applies."
      proficient: "Submitted on or before the due date and time, with no late penalty."
    - weight: 4
      description: "Submission logistics"
      preemerging: "Nothing usable reaches Canvas, or the submission cannot be opened."
      beginning: 'Several directions are not followed: for example the wrong file type, work split across repeated or separate submissions, or the script, the Makefile or the writeup missing from the submission.'
      progressing: "One submission in the right place, with one small slip, such as a file that needs renaming or a link that does not open."
      proficient: "One Canvas submission in the format the assignment asks for (a zip of cpu_monitor.sh, the Makefile and the README or writeup, as the page says); every file and link opens on the first try."
    - weight: 6
      description: "Documentation"
      preemerging: "No README or comments, and the code has almost no comments."
      beginning: 'The documentation is present but thin: it restates the code or leaves out how to build and run it (expected: comments at the non-trivial points of the script and a short README that says how to run it and what output to expect).'
      progressing: 'Documentation covers the main parts and how to build and run, with one gap or unclear passage (expected: comments at the non-trivial points of the script and a short README that says how to run it and what output to expect).'
      proficient: 'Complete and clear: comments at the non-trivial points of the script and a short README that says how to run it and what output to expect. It says what each part does and why, how to build and run, and what output to expect.'
    - weight: 4
      description: "All required files included"
      preemerging: "Half or more of the required items are missing or will not open."
      beginning: "One or two required items are missing or will not open."
      progressing: "Every required item is present, but one is incomplete, for example an empty section or an unfinished file."
      proficient: 'Every required item is present, complete and opens: cpu_monitor.sh, Makefile, and the README or writeup.'
    - weight: 3
      description: "Nothing extraneous"
      preemerging: 'The real files are buried in clutter: build output, compiled binaries, virtual environments, large data or old copies.'
      beginning: "Several unneeded items are included, such as object files, core dumps, editor or OS files (.DS_Store, *.swp) or duplicate copies."
      progressing: "One or two stray items are included, for example one compiled binary or a backup file."
      proficient: 'Only the required files are included: no build output, compiled files, core dumps, editor or OS files, duplicate or old copies, large data files, or secrets.'
    - weight: 3
      description: "Organization"
      preemerging: "Files are dumped without structure, or one file mixes unrelated work so a reader cannot find anything."
      beginning: 'A structure exists but is inconsistent: the script is hard to follow, or indentation and formatting change from file to file.'
      progressing: "The layout is clear, with one inconsistency in order, indentation or file placement."
      proficient: "The script reads top to bottom (variables, loop, fetch, compare, update), with blank lines and indentation separating the steps and the zip holds the files at one level; order, indentation and formatting are consistent, and a reader finds each part without asking."
    - weight: 3
      description: "Naming"
      preemerging: "Names the assignment specifies are ignored, and other names are cryptic or misleading (for example a.out, test1, x1, final2)."
      beginning: "Several names the assignment specifies are not used (the script is named cpu_monitor.sh and the variables are previous_cpu_usage, current_cpu_usage and threshold), or many other names are unclear, and some are cryptic single letters."
      progressing: "The names the assignment specifies are used, and other names are descriptive, with a few exceptions or one inconsistency."
      proficient: "The names the assignment specifies are used exactly (the script is named cpu_monitor.sh and the variables are previous_cpu_usage, current_cpu_usage and threshold); every other name is descriptive and follows one reasonable convention of your choosing, applied consistently, and any commits have meaningful messages."
    - weight: 10
      description: "Use of first-draft feedback"
      preemerging: "No sign that the first-draft feedback was read, and the revision does not mention it."
      beginning: "The feedback is mentioned, but the revision changes little."
      progressing: "The revision changes things in response to the feedback, and a short note says what changed and why."
      proficient: "The revision responds to the feedback throughout, and a short reflection says what changed, what did not, and why."
  readings:
    - rlink: https://linuxconfig.org/bash-scripting-tutorial
      rtitle: "Bash Scripting Tutorial"
    - rlink: https://learn.microsoft.com/en-us/windows/wsl/install
      rtitle: "How to install Linux on Windows with WSL"
      
tags:
  - shellscripting

---

> **Core Concepts - why this matters.** This assignment reinforces the essential OS topics of *the shell as the user interface to the operating system*, *composing small tools via pipes and redirection*, and *reading OS state* (here, per-core CPU usage). Shell scripting is how you glue together the system utilities the kernel exposes - a skill you will reuse to test every later program in this course.

In this tutorial, we'll create a Bash script to monitor and alert about increases in CPU usage on a Linux system. We'll break down the process into simple steps, making it easy to understand even for beginners in Bash scripting.   You will write a script that calculates the average CPU usage over all cores and checks if there's an increase beyond a predefined threshold compared to the previous minute.

## Prerequisites
1. Access to a Linux system with standard command-line tools installed (Windows users can install the [Windows Subsystem for Linux (WSL)](https://learn.microsoft.com/en-us/windows/wsl/install) for access to these tools).
2. Basic familiarity with the Linux command line and Bash scripting, or completion of [this Bash Scripting tutorial](https://linuxconfig.org/bash-scripting-tutorial).

## Step 1: Creating a Shell Script

Create a new Bash script file: 

```
nano cpu_monitor.sh
```

And add the shebang line at the top of the file, which tells the system that the script should be passed to the `/bin/bash` program for executing (as if the user had typed these commands themselves):

```
#!/bin/bash
```

## Step 2: Declaring Variables

Declare variables to store previous CPU usage and the threshold for alerting:

```
previous_cpu_usage=0
threshold=10  # You can modify this threshold as needed
```

## Step 3: Writing the Monitoring Loop

Use a `while` loop to continuously monitor the CPU usage:

```
while true; do
    # Script contents will go here
    sleep 10  # Wait for 10 seconds
done
```

## Step 4: Fetching CPU Usage Data

Now, let's write the inside body of the loop above.  **These commands go inside the while loop we've just made.**

We'll use the `top` command to get CPU usage data and `awk` for processing.  This sequence of commands is slightly different for Windows/Linux and Mac Users.

### Windows and Linux Users

```
current_cpu_usage=$(top -bn1 | grep '^%Cpu' | awk '{total += $2 + $4} END {print total/NR}')
```

This command does the following:

- `top -bn1`: Runs top in batch mode for one iteration to get the latest CPU data.
- `grep '^%Cpu'`: Filters lines starting with %Cpu.
- `awk '{total += $2 + $4} END {print total/NR}'`: Sums the user and system usage for each CPU and calculates the average.

### Mac Users

```
current_cpu_usage=$(top -l 1 -n 0 | awk '/CPU usage/ {user+=$3; sys+=$5} END {print (user+sys)/2}' | sed 's/%//g')
```

This command does the following:

- `top -l 1 -n 0`: Runs top in one iteration to get the latest CPU data.
- `awk '/CPU usage/ {user+=$3; sys+=$5} END {print (user+sys)/2}'`: Sums the user and system usage for each CPU and calculates the average. 
- `sed 's/%//g'`: Removes the percentage sign from the output.
  
## Step 5: Comparing CPU Usage and Alerting

Add an `if` statement to compare the current CPU usage with the previous and alert if the increase is beyond the threshold (we'll print the CPU usage otherwise):

```
if [ $(echo "${current_cpu_usage} > ${previous_cpu_usage} + ${threshold}" | bc) -eq 1 ]; then
    echo "Warning: Average CPU usage of ${current_cpu_usage} increased by more than $threshold% in the last minute!"
else
    echo "Average CPU Usage of ${current_cpu_usage} is below the threshold"
fi

previous_cpu_usage=${current_cpu_usage}
```

Here, the `echo` command outputs the variable `current_cpu_usage > previous_cpu_usage + threshold` and pipes that string to the `bc` tool.  To get the value of a variable (rather than using the name of the variable in the string), we enclose the variable name in the `${}` operator.  `bc` is a command line calculator, so it adds the variables together, and does a greater than comparison on the result.  It outputs `1` if it is true.  By putting the expression inside the `$()` operator, we treat the result of the command as a value.  With that value, we do an integer comparison to compare the result to `1` using the `-eq` operator.

## Step 6: Running the Script

To quit nano, press Control-X on your keyboard.  You'll be prompted to save the file you're working on, and you can say yes and hit enter to keep the same filename.  Alternatively, you can press Control-O anytime to save your file.

To run the script, first make it executable:

```
chmod a+x cpu_monitor.sh
```

Then, execute it:

```
./cpu_monitor.sh
```

## Makefile Requirements

Even though this deliverable is a shell script rather than a compiled program, include a small `Makefile` so your work runs with the same standard commands as every other assignment:

| Target       | What it must do                                                             |
| ------------ | -------------------------------------------------------------------------- |
| `make`       | A no-op build (or `chmod +x cpu_monitor.sh`) so the script is executable.   |
| `make run`   | Run `./cpu_monitor.sh`.                                                     |
| `make test`  | Run the script against a representative scenario, printing observable output.|
| `make clean` | Remove any log or temporary files the script produced.                      |

## What to Turn In

Make one Canvas submission for this assignment. You work on your own.

1. A single zip file (name it clearly), with these files at one level:
   - `cpu_monitor.sh`, with the `#!/bin/bash` line, runnable as `./cpu_monitor.sh`
   - `Makefile` with the four targets in the Makefile Requirements table above
   - A short `README` (or writeup) that says how to run the script and what output to expect
2. For the first draft, submit your work so far (for example `cpu_monitor.sh` and a few notes with your questions) by the first-draft due date. For the final draft, add a short note in the README on what you changed in response to the feedback.
3. Leave out build output and compiled files (object files, executables, core dumps), editor and OS files such as `.DS_Store` and `*.swp`, old copies, and large data files. If you submit a GitHub repository instead of a zip, add a `.gitignore` for these files.
