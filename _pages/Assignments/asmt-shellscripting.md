---
layout: assignment
permalink: Assignments/ShellScripting
title: "CS376: Operating Systems - Shell Scripting"

info:
  coursenum: CS376
  purpose: "Write a small Bash script that watches CPU usage and warns when it jumps. You practice the shell, pipes and reading operating system state."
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
      preemerging: "No README, and almost no comments in the script."
      beginning: "The documentation is thin: it restates the code or leaves out how to build and run it."
      progressing: "The documentation covers the main parts and how to build and run, with one gap or unclear passage."
      proficient: "Complete and clear: comments at the non-trivial points of the script and a short README that says how to run it and what output to expect. It explains what each part does and why."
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

> **Core Concepts.** The shell is the user's interface to the operating system. Small tools joined with pipes, and system state read from `top`, are how you will test every later program in this course.

## What to Do

You write one script, `cpu_monitor.sh`. It averages the CPU usage over all cores and warns when the average rises by more than a threshold since the last check. Work alone. Plan on two to three hours.

You need a Linux system with the standard command-line tools. On Windows, install the [Windows Subsystem for Linux](https://learn.microsoft.com/en-us/windows/wsl/install). If the shell is new to you, work through [this Bash tutorial](https://linuxconfig.org/bash-scripting-tutorial) first.

### Step 1: Create the Script

Create the file:

```
nano cpu_monitor.sh
```

Add the shebang line at the top. It tells the system to run the file with `/bin/bash`, as if you had typed each line yourself:

```
#!/bin/bash
```

### Step 2: Declare Variables

Store the previous reading and the alert threshold:

```
previous_cpu_usage=0
threshold=10  # You can modify this threshold as needed
```

### Step 3: Write the Loop

Use a `while` loop so the script keeps checking:

```
while true; do
    # Script contents will go here
    sleep 10  # Wait for 10 seconds
done
```

### Step 4: Read the CPU Usage

The next two steps go **inside the loop**. We use `top` to read CPU data and `awk` to process it. The command differs by platform.

On Windows (WSL) and Linux:

```
current_cpu_usage=$(top -bn1 | grep '^%Cpu' | awk '{total += $2 + $4} END {print total/NR}')
```

- `top -bn1` runs `top` once, in batch mode.
- `grep '^%Cpu'` keeps the lines that start with `%Cpu`.
- `awk` adds the user and system percentages on each line and prints the average.

On a Mac:

```
current_cpu_usage=$(top -l 1 -n 0 | awk '/CPU usage/ {user+=$3; sys+=$5} END {print (user+sys)/2}' | sed 's/%//g')
```

- `top -l 1 -n 0` runs `top` once.
- `awk` adds the user and system percentages and averages them.
- `sed 's/%//g'` removes the percent sign.

### Step 5: Compare and Warn

Warn if the new reading is more than the threshold above the old one. Otherwise print the reading:

```
if [ $(echo "${current_cpu_usage} > ${previous_cpu_usage} + ${threshold}" | bc) -eq 1 ]; then
    echo "Warning: Average CPU usage of ${current_cpu_usage} increased by more than $threshold% in the last minute!"
else
    echo "Average CPU Usage of ${current_cpu_usage} is below the threshold"
fi

previous_cpu_usage=${current_cpu_usage}
```

Here is how the test works. `${}` gives the value of a variable. `echo` sends the expression as text to `bc`, a command-line calculator, which prints `1` if it is true. `$()` turns that output into a value, and `-eq 1` compares it as an integer. We use `bc` because the shell cannot compare decimals.

### Step 6: Run It

In nano, press Control-O to save and Control-X to quit. Then make the script executable:

```
chmod a+x cpu_monitor.sh
```

Then run it:

```
./cpu_monitor.sh
```

To see the warning, start something busy in another terminal while the script runs.

### Step 7: Add a Makefile

Even though a script is not compiled, include a small `Makefile` so every assignment runs with the same commands:

| Target | What it does |
| --- | --- |
| `make` | Does nothing, or runs `chmod +x cpu_monitor.sh`, so the script is executable. |
| `make run` | Runs `./cpu_monitor.sh`. |
| `make test` | Runs the script on a scenario and prints what you can observe. |
| `make clean` | Removes any log or temporary files the script made. |

## What to Turn In

Make one Canvas submission. You work on your own.

1. One zip file with these files at the top level:
   - `cpu_monitor.sh`, starting with `#!/bin/bash` and runnable as `./cpu_monitor.sh`.
   - `Makefile` with the four targets above.
   - A short `README` that says how to run the script and what output to expect.
2. For the first draft, submit your work so far, such as `cpu_monitor.sh` and a few notes with your questions. For the final, add a note to the README on what you changed after the feedback.
3. Leave out compiled files, core dumps, editor and OS files (`.DS_Store`, `*.swp`), old copies and large data files. If you submit a GitHub repository, add a `.gitignore` for them.

## How It Is Graded

The rubric at the bottom of this page has one row for each piece of the script, then one row each for turning it in on time, documenting it, including every file, leaving out extras, organization and naming. The first draft is scored 1 to 3 on a short rubric. Read the Proficient column before you submit.

## Self-Check

Before you submit, check that:

- `./cpu_monitor.sh` runs without a `bash` prefix.
- The printed average is close to what `top` shows on your machine.
- Starting a busy program triggers the warning, and the script goes quiet again after it ends.
- `make test` and `make clean` both work.
