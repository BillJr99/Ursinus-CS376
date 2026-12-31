---
layout: assignment
permalink: /Assignments/Written/Warmup
title: "CS376: Operating Systems - Warmup"

info:
  goals:
    - Find the resources you need for the first week.
    - Use the syllabus to explain when work is due and how late work affects your grade.
  coursenum: CS376
  purpose: "Get set up for the course: tell me about yourself, meet the class, and read the syllabus policies that affect your grade."
  officehourspoll: "https://www.when2meet.com/?23019667-NDA7c"
  class_notebook: "https://ursinuscollege365-my.sharepoint.com/personal/wmongan_ursinus_edu/Documents/Class%20Notebooks/CS376%20Spring%202024"
  class_notebook_name: "OneNote"
  chatname: "Microsoft Teams"
  submission: "Submit this assignment in Canvas: your survey answers, your answers to the syllabus questions, and the Syllabus Quiz. There is no need to write up any documentation. You may also message me on Microsoft Teams if you have a question or want to say hello, but that is optional."
  vpn: false
  points: 15
  rubric:
    - weight: 20
      description: 'Personal survey: answers to questions 1 to 12'
      preemerging: "Fewer than six questions are answered."
      beginning: "Six to nine questions are answered, or several are one word with no detail."
      progressing: "Ten or eleven questions are answered."
      proficient: "All twelve questions are answered in the Canvas submission, numbered, with real answers (including the pseudonym question and the personalization question)."
    - weight: 5
      description: "Headshot attached to the Canvas submission"
      preemerging: "No picture is provided."
      beginning: "A picture is attached that is not a headshot of you, or it is not attached but sent separately."
      progressing: "A picture is attached, but it is too small or unclear to recognize."
      proficient: "A readable headshot picture is attached to the Canvas submission."
    - weight: 10
      description: 'Discussion forum: introduction post and one reply'
      preemerging: "Nothing is posted to the forum."
      beginning: "Only a one-line introduction is posted, with no reply."
      progressing: "The introduction is posted and the reply is missing, or the reply is posted with a very short introduction."
      proficient: "You posted a short introduction on the Canvas Introductions forum and replied to at least one other person's introduction (preferably one with no reply yet)."
    - weight: 25
      description: "Syllabus questions 1 to 10"
      preemerging: "Fewer than five answers are correct, or the questions are not answered."
      beginning: "Five to seven answers are present and correct."
      progressing: "Eight or nine answers are present and correct."
      proficient: "All ten questions are answered in the Canvas submission, numbered, and the answers match the syllabus (collaboration rules, help room, office hours, tutoring link, late penalty, extensions)."
    - weight: 10
      description: "Syllabus Quiz taken in Canvas"
      preemerging: "The quiz is not taken."
      beginning: "The quiz is started but not completed, or several policy questions are wrong."
      progressing: "The quiz is completed, with one policy question wrong."
      proficient: "The Syllabus Quiz is completed in Canvas before the due date, and you retake or review it until the late-work, closing, On-Time Submissions and finals-week answers are right."
    - weight: 8
      description: "Submitted on time"
      preemerging: "Submitted after the deliverable closed (more than 10 days late, or in finals week), or never submitted."
      beginning: "Submitted 4 to 10 days after the due date, so the late penalty of 10% per day is 40% or more."
      progressing: "Submitted 1 to 3 days after the due date, so a late penalty of 10% to 30% applies."
      proficient: "Submitted on or before the due date and time, with no late penalty."
    - weight: 5
      description: "Submission logistics"
      preemerging: "Nothing usable reaches Canvas, or the submission cannot be opened."
      beginning: 'Several directions are not followed: for example the wrong file type, work split across repeated or separate submissions, or the survey answers, the syllabus answers or the headshot missing from the submission.'
      progressing: "One submission in the right place, with one small slip, such as a file that needs renaming or a link that does not open."
      proficient: "One Canvas submission in the format the assignment asks for (one Canvas submission with your survey answers, your answers to the syllabus questions and the headshot attached, plus the quiz taken in Canvas); every file and link opens on the first try."
    - weight: 4
      description: "Documentation"
      preemerging: "No numbering or labels on your answers, so the grader cannot match them to the questions."
      beginning: "Some answers are numbered or labeled, but others are not."
      progressing: "Answers are numbered to match the questions, with one that is hard to match."
      proficient: "Complete and clear: answers numbered to match the questions so the grader can match each one. There is no README to write."
    - weight: 4
      description: "All required files included"
      preemerging: "Half or more of the required items are missing or will not open."
      beginning: "One or two required items are missing or will not open."
      progressing: "Every required item is present, but one is incomplete, for example an empty section or an unfinished file."
      proficient: 'Only the requested items are submitted: no unrelated attachments, large files or private details beyond what the questions ask.'
    - weight: 3
      description: "Nothing extraneous"
      preemerging: 'The real files are buried in clutter: build output, compiled binaries, virtual environments, large data or old copies.'
      beginning: "Several unneeded items are included, such as object files, core dumps, editor or OS files (.DS_Store, *.swp) or duplicate copies."
      progressing: "One or two stray items are included, for example one compiled binary or a backup file."
      proficient: 'Only the required files are included: no build output, compiled files, core dumps, editor or OS files, duplicate or old copies, large data files, or secrets.'
    - weight: 3
      description: "Organization"
      preemerging: "Files are dumped without structure, or one file mixes unrelated work so a reader cannot find anything."
      beginning: 'A structure exists but is inconsistent: the answers is hard to follow, or indentation and formatting change from file to file.'
      progressing: "The layout is clear, with one inconsistency in order, indentation or file placement."
      proficient: "Survey answers and syllabus answers sit in two clearly labeled sections, in the order of the questions; order, indentation and formatting are consistent, and a reader finds each part without asking."
    - weight: 3
      description: "Naming"
      preemerging: "Names are cryptic or misleading (for example a.out, test1, x1, final2), with no convention you can follow."
      beginning: "Many names are unclear, or the convention changes from file to file, and some are cryptic single letters."
      progressing: "Names are descriptive and mostly consistent, with a few exceptions."
      proficient: "Any names the assignment specifies are used exactly; every other name is descriptive and follows one reasonable convention of your choosing, applied consistently, and any commits have meaningful messages."
  
tags:
  - introduction
  
---

> **Core Concepts.** The tools you set up in the first weeks (a compiler, a debugger and a Linux shell) carry through every lab. Get them working now.

## What to Do

You work alone. Plan on about an hour.

### Part 1: Personal Survey (5 Pts)

Answer these in your Canvas submission, numbered to match. Blunt honesty is welcome.

1. Your name, your nickname (if you have one) and your pronouns.
2. Why are you taking the course?
3. What are you majoring in, or thinking of majoring in?
4. What might you want to do after Ursinus?
5. What computer science or programming experience do you have?
6. What are you most excited about in this course?
7. What worries you most?
8. What is your dream job? Is there a way we could personalize the course to your goals?
9. A fun fact about yourself.
10. Anything else I should know?
11. We share work electronically. Would you like to use a pseudonym on your work, and what name?
12. Attach a headshot to the submission. It helps me learn names and form groups.

### Part 2: Meet the Class

1. Post a short introduction on the Canvas Introductions forum.
2. Reply to at least one introduction that has no reply yet. If all have one, reply to anyone.

The Water Cooler forum is there for social chat.

### Part 3: Syllabus (10 Pts)

Read [the syllabus]({{ site.baseurl }}). Then answer these in your Canvas submission, numbered to match:

1. True or false: if you work with a buddy on a lab, you may look at your buddy's code and show yours.
2. True or false: the same is allowed for regular assignments.
3. True or false: you may look at a classmate's code during a regular assignment.
4. True or false: on labs we cannot email or copy each other's code, and our submissions should be substantially unique.
5. True or false: if I am failing, I can request an incomplete to submit earlier assignments.
6. Where is the help room?
7. When and where are my office hours?
8. What is the link to sign up for one-on-one tutoring with the Institute for Student Success?
9. What is the grade reduction per day for late work?
10. How many extensions can you request, and how do you ask?

Extra credit (+2): send me a selfie in the help room.

### Part 4: Syllabus Quiz

Take the Syllabus Quiz in Canvas. Read the syllabus on late work, when deliverables close, the On-Time Submissions category and finals week first. You may retake it. It asks:

1. How much is taken off a late deliverable for each day it is late? (5%, 15%, 20% or 10% per day)
2. When does a deliverable close? (10 days after its due date or the last class day if that comes first; the day after it is due; never; 15 days after its due date)
3. How does On-Time Submissions affect my grade? (20% of the grade and only missed deliverables count; 10% of the grade and each late item takes 1 point; extra credit; 10% of the grade and each late item takes 5 points)
4. Is work accepted during finals week or after the last class? (yes with the penalty; no, never; yes if I email first; only during finals week)

### Optional: Office Hours Poll

This is not graded. [Select every block](https://www.when2meet.com/?23019667-NDA7c) where you could attend for at least 30 minutes, so I can set hours that work for most of us. A pseudonym is fine.

We also use a [shared class notebook]({{ page.info.class_notebook }}) for notes, whiteboard photos and reflection prompts.

## What to Turn In

Make one Canvas submission:

1. A text entry or document with your numbered survey answers (1 to 12) and syllabus answers (1 to 10), and the headshot attached.
2. The Syllabus Quiz, taken in Canvas.
3. Your forum introduction and one reply.

No other files or documentation are needed.

## How It Is Graded

The rubric at the bottom of this page has one row for each part, plus rows for turning it in on time and in the right place, numbering your answers, and keeping the submission clean. If your work matches every Proficient entry, you have full credit.

## Self-Check

- Did you answer all 12 survey questions and all 10 syllabus questions, each numbered?
- Is the headshot attached to the Canvas submission?
- Did you post an introduction and one reply?
- Did you finish the quiz?
