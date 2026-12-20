---
layout: assignment
permalink: Projects/FinalExam
title: "CS376: Operating Systems - Final Exam"

info:
  coursenum: CS376
  purpose: "Study one chapter of a small working kernel, then teach it to the class with a short talk and a live demo. You connect what you learned all semester to real kernel code."
  points: 100
  goals:
    - To describe in detail the functionality of a major aspect of an operating system

  rubric:
    - weight: 14
      description: "Accurate explanation of the chosen 539 Kernel chapter(s)"
      preemerging: "The chapter is not explained."
      beginning: "The chapter is summarized, but some parts are copied or wrong."
      progressing: "The main ideas are explained, with one significant error or gap."
      proficient: "The main ideas of your chapter (boot process, segmentation, interrupts or process management) are explained correctly and in your own words, with no significant errors."
    - weight: 8
      description: "Connection to course concepts"
      preemerging: "No connection to the course is made."
      beginning: "Connections are stated in general terms only."
      progressing: "One specific connection is made."
      proficient: "The presentation ties the chapter back to kernel internals, scheduling, memory or file systems from this course, with at least two specific connections."
    - weight: 10
      description: "Walkthrough of the kernel source code"
      preemerging: "No source code is discussed."
      beginning: "Code appears on slides without explanation."
      progressing: "Code is shown, but only part of it is explained."
      proficient: "You walk through the actual source code from the chapter, showing the key functions or data structures and what each one does."
    - weight: 14
      description: "Demo of the chapter's features"
      preemerging: "There is no demo."
      beginning: "A demo is attempted, but it fails or is shown without explanation."
      progressing: "The demo runs, but one feature is not shown or explained."
      proficient: "A working demo of the chapter's features runs live or from a recording, shows the kernel behavior the chapter describes, and you explain what the audience sees."
    - weight: 5
      description: "Presentation length of about 20 minutes"
      preemerging: "The presentation is shorter than 10 or longer than 30 minutes."
      beginning: "The presentation runs between 10 and 30 minutes."
      progressing: "The presentation runs between 15 and 25 minutes."
      proficient: "The presentation runs between 18 and 22 minutes, including the demo."
    - weight: 8
      description: "Slides and delivery"
      preemerging: "No slides or organized presentation are given."
      beginning: "Slides are crowded or read word for word."
      progressing: "Slides are clear, with one part hard to follow or read aloud."
      proficient: "Slides have readable text and clear figures, the order follows a logical story, and speakers face the audience instead of reading slides."
    - weight: 7
      description: "Every group member presents. If you present virtually, your overall assignment grade cannot exceed a B. If you do not present, it cannot exceed a C."
      preemerging: "Only one member presents."
      beginning: "One member presents most of it."
      progressing: "Every member presents, but the split is uneven."
      proficient: "Every member (up to 3) presents a portion of roughly equal length and answers questions on their part."
    - weight: 6
      description: "Answering questions"
      preemerging: "Questions are not answered."
      beginning: "Several questions are answered incorrectly or avoided."
      progressing: "Most questions are answered correctly."
      proficient: "Questions from the class are answered correctly and without needing a long pause, and you say so when you do not know."
    - weight: 5
      description: "Submitted on time"
      preemerging: "Submitted after the deliverable closed (more than 10 days late, or in finals week), or never submitted."
      beginning: "Submitted 4 to 10 days after the due date, so the late penalty of 10% per day is 40% or more."
      progressing: "Submitted 1 to 3 days after the due date, so a late penalty of 10% to 30% applies."
      proficient: "Submitted on or before the due date and time, with no late penalty."
    - weight: 4
      description: "Submission logistics"
      preemerging: "Nothing usable reaches Canvas, or the submission cannot be opened."
      beginning: 'Several directions are not followed: for example the wrong file type, work split across repeated or separate submissions, or the slides, the demo material or the member list missing from the submission.'
      progressing: "One submission in the right place, with one small slip, such as a file that needs renaming or a link that does not open."
      proficient: "One Canvas submission in the format the assignment asks for (one Canvas submission per group with the slides, the demo files or recording link, and a list of all group members); every file and link opens on the first try."
    - weight: 6
      description: "Documentation"
      preemerging: "No sources on the slides and no demo README, so nobody can reproduce the demo."
      beginning: "The slides give few sources, or the README leaves out how to run the demo."
      progressing: "The slides cite the chapter and the README explains the demo, with one gap or unclear passage."
      proficient: "Complete and clear: slides that cite the chapter and any sources, and a short README on how to run the demo. It explains what each part does and why."
    - weight: 4
      description: "All required files included"
      preemerging: "Half or more of the required items are missing or will not open."
      beginning: "One or two required items are missing or will not open."
      progressing: "Every required item is present, but one is incomplete, for example an empty section or an unfinished file."
      proficient: 'Every required item is present, complete and opens: the slides, the demo files or recording link, a README for the demo, and the member list.'
    - weight: 3
      description: "Nothing extraneous"
      preemerging: 'The real files are buried in clutter: build output, compiled binaries, virtual environments, large data or old copies.'
      beginning: "Several unneeded items are included, such as object files, core dumps, editor or OS files (.DS_Store, *.swp) or duplicate copies."
      progressing: "One or two stray items are included, for example one compiled binary or a backup file."
      proficient: 'Only the required files are included: no build output, compiled files, core dumps, editor or OS files, duplicate or old copies, large data files, or secrets.'
    - weight: 3
      description: "Organization"
      preemerging: "Files are dumped without structure, or one file mixes unrelated work so a reader cannot find anything."
      beginning: 'A structure exists but is inconsistent: the slides is hard to follow, or indentation and formatting change from file to file.'
      progressing: "The layout is clear, with one inconsistency in order, indentation or file placement."
      proficient: "The slides follow a clear order (chapter overview, concepts, code, demo, connections), and the demo files sit in one folder; order, indentation and formatting are consistent, and a reader finds each part without asking."
    - weight: 3
      description: "Naming"
      preemerging: "Names are cryptic or misleading (for example a.out, test1, x1, final2), with no convention you can follow."
      beginning: "Many names are unclear, or the convention changes from file to file, and some are cryptic single letters."
      progressing: "Names are descriptive and mostly consistent, with a few exceptions."
      proficient: "Any names the assignment specifies are used exactly; every other name is descriptive and follows one reasonable convention of your choosing, applied consistently, and any commits have meaningful messages."
  readings:
    - rlink: "https://539kernel.com/A_Journey_in_Creating_an_Operating_System_Kernel_The_539kernel_Book.pdf"
      rtitle: "The 539 Kernel by Md Q Hussain"

tags:
  - kernel
  - project

---

> **Core Concepts.** The final ties the course together. Whichever chapter you choose (boot process, segmentation, interrupts or process management), connect it to the kernel internals, scheduling, memory and file-system ideas you practiced all semester.

## What to Do

Work in a group of up to 3. Choose one chapter, or a few, of the [539 Kernel](https://539kernel.com/A_Journey_in_Creating_an_Operating_System_Kernel_The_539kernel_Book.pdf) book. Present it in a 20 minute talk with a demo of its features, in the final exam period. See the syllabus for the date and time. Plan on about ten hours of group work.

1. Read your chapter. Note which functions and data structures do the main work.
2. Build and run the chapter's kernel code so you have something to demo.
3. Write your slides. Cover what the chapter does, a walk through the key source code, and at least two connections to topics from this course.
4. Practice the talk. Every group member presents part of it, and you leave time for questions.
5. Run the demo and say out loud what the audience is seeing.

## What to Turn In

Make one Canvas submission per group. One member submits for the group.

1. The slides, as PDF or PowerPoint. They cite the 539 Kernel chapter and any other sources.
2. The demo files, or a link to a recording of the demo.
3. A short `README` that says how to run the demo and what output to expect.
4. A list of all group members.
5. Leave out build output, compiled files, editor and OS files, large data files and old copies.

Name files so they say whose work it is and what it is, and follow the same pattern for all of them. For example, `CS376-Final-Chapter5-slides.pdf`.

## How It Is Graded

The rubric at the bottom of this page has one row for each part of the talk, each member presenting, answering questions, and the standard rows for turning it in on time, documenting it, including every file, leaving out extras, organization and naming. Read the Proficient column before you submit.

## Self-Check

- Your slides name the chapter and the sources.
- The talk fits in about 20 minutes. Time a full practice run.
- You show real source code and explain what each key function does.
- You made at least two specific connections to course topics.
- The demo works from a clean start, or you have a recording ready.
- Each member knows which part they present.
