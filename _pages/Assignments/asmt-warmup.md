---
layout: assignment
permalink: /Assignments/Written/Warmup
title: "CS376: Operating Systems - Warmup"

info:
  coursenum: CS376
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
      preemerging: "No numbering or labels on your answers, and the code has almost no comments."
      beginning: 'The documentation is present but thin: it restates the code or leaves out how to build and run it (expected: answers numbered to match the questions so the grader can match each one (there is no README)).'
      progressing: 'Documentation covers the main parts and how to build and run, with one gap or unclear passage (expected: answers numbered to match the questions so the grader can match each one (there is no README)).'
      proficient: 'Complete and clear: answers numbered to match the questions so the grader can match each one (there is no README). It says what each part does and why, how to build and run, and what output to expect.'
    - weight: 4
      description: "Nothing extraneous"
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
      preemerging: "Names ignore the assignment and the style guide (for example a.out, test1, x1, final2)."
      beginning: "Many names are unclear or ignore what the assignment asks for (the headshot file has a sensible name and any pseudonym you asked to use is used consistently), and some are cryptic single letters."
      progressing: "Names follow the assignment and are descriptive, with a few exceptions."
      proficient: "Names follow the assignment exactly (the headshot file has a sensible name and any pseudonym you asked to use is used consistently), identifiers are descriptive and in one consistent style, and any commits have meaningful messages."
  
tags:
  - introduction
  
---

> **Core Concepts - why this matters.** This warmup sets up the foundation for the essential OS topics ahead: getting your development environment working (compilers, debuggers, a Linux shell) and understanding the course's policies. Everything you build this semester - from C memory debugging to modifying the Linux kernel - depends on the toolchain you set up here, so take the time to get it running now.

The purpose of this assignment is to get us set up for the course, both by getting to know each other better, and by setting up the software environment.

## Personal Survey (5 Pts)

I gave a couple of fun facts about myself in the class, but I want to get to know you all better. So please submit answers to the following questions in your Canvas submission for this assignment.  You may also send me a private message on {{ page.info.chatname }}, but that is optional.

1.  Your Name, Your Nickname (if applicable) / Preferred Pronouns
2.  What is your reason for taking the course? (Blunt honesty is perfectly fine here, if applicable)
3.  What are you majoring in / interested in majoring in?
4.  What do you think you might want to do after Ursinus?
5.  Have you had any experience with computer science / programming? 
6.  What are you most excited about in this course?
7.  What are you the most worried about in this course?
8.  What is your dream job?  What do you want to do with computing?  Are there ways in which we could personalize this course to help you explore your personal goals and passions?
9.  A fun fact about yourself
10.  Anything else you think I should know?
11.  We will be sharing work with each other through electronic means.  To protect your privacy, you are welcome to use a pseudonym on your work in lieu of your name.  Let me know if you'd like to use a pseudonym on your assignments, and what name you'll use.
12.  Please attach **a headshot** picture to your Canvas submission. I will use this to help get to know your name, but we will also use this in class to arrange groups.
13. Please post a short introduction and a hello to the class on the Canvas Introductions discussion forum.  There is also a Water Cooler discussion group that you can use for social discussions as well!
14. Please post a reply to at least one person's introduction that does not yet have a response.  If everyone has at least one reply, feel free to reply to anyone!

## Web Poll for Office Hours

You will not be graded on this, but I want to setup my office hours so that everyone can make at least one of them. Please [click here]({{ page.info.officehourspoll }}) and select every block in which you can attend at least 30 minutes in your schedule. You may use a pseudonym or post anonymously if you wish.

## Class Resources

### Class Notebook

We will use an electronic shared notebook throughout the class.  You'll be able to take notes there, see the whiteboard notes that I create, and respond to some reflective journal prompts throughout the course.  We'll use [{{page.info.class_notebook_name}}]({{ page.info.class_notebook }}), which you can access through this link.

{% if page.info.vpn %}
### VPN

You can access the Ursinus network remotely by using a Virtual Private Network (VPN).  This is a protocol and software package that connect your computer to the Ursinus network using your login and password, allowing you to access computers and resources (like library resources) that would normally require you to be physically located on the campus network.  When submitting class exercises, you will connect to the VPN so that we can authenticate and determine which student is completing which exercise.

**If you are planning to access course materials while off-campus, for example, if you are a commuting student, please install the VPN software per the instructiosn above on your computer.  I will request that you be given access to the VPN in the beginning of the semester, so you may not have access immediately on the first day.  If you find that you are unable to connect to the VPN the first time you need it for an assignment or exercise, contact me and I will reach out to Tech Support to get you access.**

If you are not a commuter student, please skip this step!
{% endif %}

## Syllabus (10 Pts)

Please take a moment to familiarize yourself with [the course syllabus]({{ site.baseurl }}). Then, **please include your answers to the following questions in your Canvas submission**

1.  True/False: If you choose to work with a buddy, you are allowed to look at your buddy's code and show them your code during labs
2.  True/False: If you choose to work with a buddy, you are allowed to look at your buddy's code and show them your code for regular assignments.
3.  True/False: You may look at a classmate's code during a regular assignment.
4.  True/False: Although I can work with my buddy on labs, we cannot email or copy each other's code directly, and our submissions should be substantially unique.
5.  True/False: I can request an incomplete if I am failing the class in order to submit assignments from earlier in the semester.
6.  Where is the help room located?
7.  When and where are my office hours?
8.  What is the link to sign up for one-on-one tutoring with the Institute for Student Success?
9.  What is the grade reduction per day for late work?
10.  How many extensions can you request, and how do you go about doing so?
<!--11.  What happens if you show up after the lecture has already started?-->
11.  Extra credit (+2) Send me a selfie of yourself inside of the help room.

### Syllabus Quiz

Take the Syllabus Quiz in Canvas.  It is built from this course's syllabus, so read the parts about late work, when assignments close, the On-Time Submissions category, and final exams week first.  These are the questions it asks about those policies, and you will pick your answers in Canvas:

1.  How much is taken off a late deliverable for each day it is late?
    - a) 5% per day
    - b) 15% per day
    - c) 20% per day
    - d) 10% per day

2.  When does a deliverable close, so that Canvas no longer accepts it?
    - a) 10 days after its due date, or the last class day if that comes first
    - b) The day after it is due
    - c) It never closes, so I can submit at any time
    - d) 15 days after its due date

3.  How does the On-Time Submissions category affect my grade?
    - a) It is worth 20% of the final grade, and it only counts missed deliverables
    - b) It is worth 10% of the final grade, and each late item takes 1 point off it
    - c) It is extra credit and cannot lower my grade
    - d) It is worth 10% of the final grade, and each late item takes 5 points off it

4.  Will work be accepted during final exams week or after the final class meeting?
    - a) Yes, with the usual late penalty
    - b) No. Nothing is accepted then, even with a late penalty or an accommodation
    - c) Yes, if I email the instructor first
    - d) Only during final exams week, not after it

## What to Turn In

Make one Canvas submission for this assignment. You work on your own.

1. A text entry or document with your numbered answers to the personal survey (questions 1 to 12) and to the syllabus questions (1 to 10), plus the headshot picture attached to the same submission.
2. Take the Syllabus Quiz in Canvas. It is a separate Canvas quiz, not part of the file.
3. Post your introduction on the Canvas Introductions discussion forum and reply to at least one other person's introduction.
4. No other files or documentation are needed.
