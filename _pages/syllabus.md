---
layout: syllabus
permalink: /
title: "CS376: Operating Systems"
    
info:
  course_number: CS376
  course_sections: 
  - section: "A"
  course_title: "Operating Systems"
  credit_hours: "4 Semester Hours"
  course_homepage: "https://www.billmongan.com/Ursinus-CS376/"
  class_notebook: https://ursinuscollege365-my.sharepoint.com/personal/wmongan_ursinus_edu/Documents/Class%20Notebooks/CS376%20Spring%202024
  ical: files/CS376.ics
  teamshelproom: "https://teams.microsoft.com/l/team/19%3A-VHyn6O2G6VnIfcM9tVFRxJvPDXTW8BJ0Dwgw4te7Hw1%40thread.tacv2/conversations?groupId=bddc5e35-58b6-44ec-a9a0-963c03f26de2&tenantId=921f1c03-8689-4e60-a722-f5ea581e00fe"
  course_prerequisites: "CS274 Computer Architecture"
  course_start_date: "2024/01/15"
  course_end_date: "2024/05/01"
  course_description: "Fundamental concepts of operating systems. Sequential processes, concurrent processes, resource management, scheduling, synchronization, file systems, and computer security. Projects include writing of a program to simulate major components of an operating system. Pre- or co-requisite: CS-274. Offered in the spring of even years. Three hours per week. Four semester hours."
  welcome_message: "Welcome to CS376!"
  class_meets_days:
    isM: false
    isT: true
    isW: false
    isR: true
    isF: false 
    isS: false
    isU: false
  class_meets_locations:
  - section:
    - day: "T"
      starttime: "10:00 AM"
      endtime: "11:15 AM"
      place: "PFA 007"
    - day: "R"
      starttime: "10:00 AM"
      endtime: "11:15 AM"
      place: "PFA 007" 
  midtermexam: 
    - mdate: "TBD"
      mstarttime: "TBD"
      mendtime: "TBD"
      mroom: "TBD"       
  finalexam: 
    - fdate: "2024/05/04"
      fstarttime: "1:00 PM"
      fendtime: "4:00 PM"
      froom: "PFA 007"  
  late_penalty_per_period: 10
  late_penalty_period: "day"
  deliverable_lock_days: 10
  banner: |
    <div style="width: 100%; display: table; border-collapse:separate; border-spacing:5px;">
    <div style="width: 100%; display: table-row;">
        <div style="display: table-cell; padding:5px; width:33%;">
            <a title="Maxtremus, CC0, via Wikimedia Commons" href="https://commons.wikimedia.org/wiki/File:Round-robin_schedule_quantum_3.png"><img width="100%" alt="Round-robin schedule quantum 3" src="https://commons.wikimedia.org/w/index.php?title=Special:Redirect/file/Round-robin_schedule_quantum_3.png"></a>
        </div>
        <div style="display: table-cell; padding:5px; width:33%;">
            <a title="Huihermit, CC0, via Wikimedia Commons" href="https://commons.wikimedia.org/wiki/File:MINIX_3.2_Top_Command.png"><img width="100%" alt="MINIX 3.2 Top Command" src="https://commons.wikimedia.org/w/index.php?title=Special:Redirect/file/MINIX_3.2_Top_Command.png"></a>
        </div>
        <div style="display: table-cell; padding:5px; width:33%;">
            <a title="Traced by User:Stannered, original by en:User:Dysprosia, BSD &lt;http://opensource.org/licenses/bsd-license.php&gt;, via Wikimedia Commons" href="https://commons.wikimedia.org/wiki/File:Virtual_address_space_and_physical_address_space_relationship.svg"><img width="100%" alt="Virtual address space and physical address space relationship" src="https://commons.wikimedia.org/w/index.php?title=Special:Redirect/file/Virtual_address_space_and_physical_address_space_relationship.svg"></a>
        </div>
    </div>
    </div>
    
instructors:
- name: William Mongan
  title: Professor
  email: wmongan@ursinus.edu
  phone: "610-409-3268"
  office: "Pfahler Hall 101L"
  webpage_url: "http://www.billmongan.com"
  picture: https://www.billmongan.com/images/profile.png
  officehourssignup: "https://cal.com/billmongan/10min"
  officehours:
  - day: "T"
    starttime: "11:30 AM"
    endtime: "2:30 PM"
    location: "Pfahler Hall 101L"  
  - day: "R"
    starttime: "11:30 AM"
    endtime: "2:30 PM"
    location: "Pfahler Hall 101L"         
    
textbooks:
- title: "Operating System Concepts"
  authors: "Abraham Silberschatz"
  edition: "10th Edition"
  isbn: "9781119320913"
  link: https://ursinus.bncollege.com/c/Operating-Systems-Concepts/p/MBS_2765951_dg
  isrequired: true 
  freelyavailable: false
- title: "Computer Systems: A Programmer's Perspective"
  authors: "Randal Bryant and David O'Hallaron"
  edition: "3rd Edition"
  isbn: "9780134092669"
  link: https://www.amazon.com/Computer-Systems-Programmers-Perspective-3rd/dp/013409266X
  isrequired: false 
  freelyavailable: false  
- title: "Principles of Concurrent and Distributed Programming"
  authors: "Mordechai Ben-Ari"
  edition: "2nd Edition"
  isbn: "0321312839"
  link: https://www.amazon.com/Principles-Concurrent-Distributed-Programming-2nd/dp/032131283X
  isrequired: false 
  freelyavailable: false    
- title: "Linux Kernel Development"
  authors: "Robert Love"
  edition: "2nd Edition"
  isbn: "9780672327209"
  link: https://litux.nl/mirror/kerneldevelopment/0672327201/toc.html
  isrequired: false
  freelyavailable: https://litux.nl/mirror/kerneldevelopment/0672327201/toc.html
- title: "The Little Book of Semaphores"
  authors: "Allen B. Downey"
  edition: "Version 2.2.1"
  link: https://greenteapress.com/semaphores/LittleBookOfSemaphores.pdf
  isrequired: false
  freelyavailable: https://greenteapress.com/semaphores/LittleBookOfSemaphores.pdf
- title: "A Journey in Creating an Operating System"
  authors: "Md Q Hussain"
  link: "https://539kernel.com/A_Journey_in_Creating_an_Operating_System_Kernel_The_539kernel_Book.pdf"
  isrequired: false
  freelyavailable: "https://539kernel.com/A_Journey_in_Creating_an_Operating_System_Kernel_The_539kernel_Book.pdf"

objectives:
- objective: "To write thread-safe multithreaded programs"
- objective: "To utilize the programming facilities of modern operating systems for interprocess communication, including structures such as the file system, shared memory, and message passing"
- objective: "To explain the structure and organization of a modern file system"
- objective: "To explain the principles of abstraction as they pertain to running processes on modern computing hardware"
- objective: "To utilize system calls to manage processes, memory, and file systems"
- objective: "To explain and manipulate the data structures and algorithms that underly modern operating systems"

goals:
- goal: "To use, develop and become familiar with programming constructs that interface with the operating system to provide functionality to the programmer and the user"
- goal: "To write portable systems-level applications"
- goal: "To coordinate threads using shared memory and distributed message-passing on a variety of platforms"
- goal: "To design and implement core operating system functionality"

grade_breakdown:
- category: "Homework Assignments"
  weight: "35%"
- category: "Labs"
  weight: "40%"
- category: "Final Exam"
  weight: "15%"
- category: "On-Time Submissions"
  weight: "10%"

letter_grades:
- letter: "A+"
  range: "96.9-100"
- letter: "A"
  range: "93-96.89"
- letter: "A-"
  range: "89.5-92.99"
- letter: "B+"
  range: "87-89.49"
- letter: "B"
  range: "83-86.99"
- letter: "B-"
  range: "79.5-82.99"
- letter: "C+"
  range: "77-79.49"
- letter: "C"
  range: "73-76.99"
- letter: "C-"
  range: "69.5-72.99"
- letter: "D+"
  range: "67-69.49"
- letter: "D"
  range: "63-66.99"
- letter: "D-"
  range: "59.5-62.99"
- letter: "F"
  range: "0-59.49" 

schedule:
  - week: "0"
    date: "1"
    title: "Course Overview"
    link: "../Ursinus-CS376-Overview"
    deliverables:
      - dtitle: "Homework Assignment: Warmup Handed Out"
        dlink: "Assignments/Written/Warmup"
        points: 15
        rubricpath: "_pages/Assignments/asmt-warmup.md"
  - week: "1"
    date: "0"
    title: "Introduction to C Programming, gdb, and Valgrind"
    link: "./files/lectures/introc.pptx"
    deliverables:
      - dtitle: "Homework Assignment: Warmup Due"
        dlink: "Assignments/Written/Warmup"
        points: 15
        rubricpath: "_pages/Assignments/asmt-warmup.md"
      - dtitle: "Homework Assignment: Shell Scripting Handed Out"
        dlink: "Assignments/ShellScripting"
        points: 100
        rubricpath: "_pages/Assignments/asmt-shellscripting.md"
    readings:
      - rtitle: "Silberschatz, OS Concepts, Ch. 1-2"
        rlink: false
      - rtitle: "Love, Linux Kernel Development, Ch. 19, Appendix A"
        rlink: false
  - week: "1"
    date: "1"
    title: "Introduction to C Programming, gdb, and Valgrind"
    deliverables:
      - dtitle: "Lab: Debugging and Memory Management in C Handed Out"
        dlink: "Labs/MemoryDebugC"
        points: 100
        rubricpath: "_pages/Labs/lab-memorydebugc.md"
  - week: "2"
    date: "0"
    title: "Introduction to C Programming, gdb, and Valgrind"
    deliverables:
      - dtitle: "Homework Assignment: Shell Scripting First Draft Due"
        dlink: "Assignments/ShellScripting"
        points: 21
        rubricpath: "_pages/Assignments/asmt-shellscripting.md"
        rubricsection: first_draft
  - week: "2"
    date: "1"
    title: "File I/O"
    link: "./files/lectures/fileio.pptx"
    readings:
      - rtitle: "Silberschatz, OS Concepts, Ch. 13, 20.8"
        rlink: false
  - week: "3"
    date: "0"
    title: "File I/O"
    deliverables:
      - dtitle: "Lab: Debugging and Memory Management in C Due"
        dlink: "Labs/MemoryDebugC"
        points: 100
        rubricpath: "_pages/Labs/lab-memorydebugc.md"
      - dtitle: "Homework Assignment: File I/O Handed Out"
        dlink: "Assignments/FileIO"
        points: 100
        rubricpath: "_pages/Assignments/asmt-fileio.md"
      - dtitle: "Homework Assignment: Shell Scripting Due"
        dlink: "Assignments/ShellScripting"
        points: 100
        rubricpath: "_pages/Assignments/asmt-shellscripting.md"
  - week: "3"
    date: "1"
    title: "File I/O"
  - week: "4"
    date: "0"
    title: "File I/O"
  - week: "4"
    date: "1"
    title: "Interprocess Communication and The Shell"
    link: "./files/lectures/shellipc.pptx"
    deliverables:
      - dtitle: "Homework Assignment: File I/O First Draft Due"
        dlink: "Assignments/FileIO"
        points: 21
        rubricpath: "_pages/Assignments/asmt-fileio.md"
        rubricsection: first_draft
    readings:
      - rtitle: "Silberschatz, OS Concepts, Ch. 20.11"
        rlink: false
      - rtitle: "Working in the Terminal (LiaScript activity)"
        rlink: "https://www.billmongan.com/LiaScript/?https://raw.githubusercontent.com/BillJr99/Ursinus-Exercises/main/Terminal/liascript-terminal.md"
  - week: "5"
    date: "0"
    title: "Interprocess Communication and The Shell"
  - week: "5"
    date: "1"
    title: "Interprocess Communication and The Shell"
    deliverables:
      - dtitle: "Homework Assignment: File I/O Due"
        dlink: "Assignments/FileIO"
        points: 100
        rubricpath: "_pages/Assignments/asmt-fileio.md"
      - dtitle: "Lab: Shell Handed Out"
        dlink: "Labs/Shell"
        points: 100
        rubricpath: "_pages/Labs/lab-shell.md"
  - week: "6"
    date: "0"
    title: "Interprocess Communication and The Shell"
  - week: "6"
    date: "1"
    title: "Interprocess Communication and The Shell"
  - week: "8"
    date: "0"
    title: "Multithreading and Cache Considerations"
    link: "./files/lectures/threading.pptx"
    deliverables:
      - dtitle: "Lab: Volatile Variables and Thread Visibility (Optional)"
        dlink: "Labs/Volatile"
        points: 100
        rubricpath: "_pages/Labs/lab-volatile.md"
    readings:
      - rtitle: "LLNL, pthreads Tutorial"
        rlink: "https://computing.llnl.gov/tutorials/pthreads/"
      - rtitle: "Sutter, Eliminate False Sharing"
        rlink: "https://web.archive.org/web/20130608192907/https://www.drdobbs.com/parallel/eliminate-false-sharing/217500206"
      - rtitle: "Silberschatz, OS Concepts, Ch. 4, 6.1-6.2"
        rlink: false
  - week: "8"
    date: "1"
    title: "Mutual Exclusion"
    link: "./files/lectures/mutex.pptx"
    deliverables:
      - dtitle: "Lab: Shell Due"
        dlink: "Labs/Shell"
        points: 100
        rubricpath: "_pages/Labs/lab-shell.md"
      - dtitle: "Homework Assignment: Threaded Programming Handed Out"
        dlink: "Assignments/Threads"
        points: 100
        rubricpath: "_pages/Assignments/asmt-threads.md"    
      - dtitle: "Final Exam Handed Out"
        dlink: "Projects/FinalExam"
        points: 100        
        rubricpath: "_pages/Projects/proj-final.md"
    readings:
      - rtitle: "Dijkstra, Cooperating Sequential Processes, Pt. 1"
        rlink: "http://www.cs.utexas.edu/users/EWD/transcriptions/EWD01xx/EWD123.html"
      - rtitle: "Dijkstra, Cooperating Sequential Processes, Pt. 2"
        rlink: "http://www.cs.utexas.edu/users/EWD/transcriptions/EWD01xx/EWD123-2.html"
      - rtitle: "Silberschatz, OS Concepts, Ch. 7-8"
        rlink: false
  - week: "9"
    date: "0"
    title: "Semaphores"
    link: "./files/lectures/semaphores.pptx"
    readings:
      - rtitle: "Silberschatz, OS Concepts, Ch. 6.6"
        rlink: false
      - rtitle: "Downey, Little Book of Semaphores, Ch. 4, Appendix A-B"
        rlink: false
  - week: "9"
    date: "1"
    title: "Condition Variables and Monitors"
    link: "./files/lectures/monitors.pptx"
    deliverables:
      - dtitle: "Homework Assignment: Threaded Programming First Draft Due"
        dlink: "Assignments/Threads"
        points: 21
        rubricpath: "_pages/Assignments/asmt-threads.md"
        rubricsection: first_draft
    readings:
      - rtitle: "Silberschatz, OS Concepts, Ch. 6.7"
        rlink: false
  - week: "10"
    date: "0"
    title: "Process Management"
    link: "./files/lectures/processes.pptx"
    deliverables:
      - dtitle: "Lab: Booting a Custom Linux Kernel Handed Out"
        dlink: "Projects/BootingCustomKernel"
        points: 100
        rubricpath: "_pages/Projects/proj-booting.md"
    readings:
      - rtitle: "Silberschatz, OS Concepts, Ch. 3"
        rlink: false
  - week: "10"
    date: "1"
    title: "Process Management"
    readings:
      - rtitle: "Love, Linux Kernel Development, Ch. 2"
        rlink: false
    deliverables:
      - dtitle: "Homework Assignment: Threaded Programming Due"
        dlink: "Assignments/Threads"
        points: 100
        rubricpath: "_pages/Assignments/asmt-threads.md"
  - week: "11"
    date: "0"
    title: "Representing Processes and Threads in Linux"
    link: "./files/lectures/linuxprocesses.pptx"
    deliverables:
      - dtitle: "Lab: Booting a Custom Linux Kernel Due"
        dlink: "Projects/BootingCustomKernel"
        points: 100
        rubricpath: "_pages/Projects/proj-booting.md"
      - dtitle: "Lab: System Calls and Processes in the Linux Kernel Handed Out"
        dlink: "Projects/SyscallProcess"
        points: 100
        rubricpath: "_pages/Projects/proj-syscallprocess.md"
    readings:
      - rtitle: "Linux Kernel Internals - Linux Task Management"
        rlink: "http://tldp.org/LDP/lki/lki-2.html"
      - rtitle: "Silberschatz, OS Concepts, Ch. 20.1-2.4, 20.9"
        rlink: false
      - rtitle: "Love, Linux Kernel Development, Ch. 3"
        rlink: false
  - week: "11"
    date: "1"
    title: "Representing Processes and Threads in Linux"
  - week: "12"
    date: "0"
    title: "CPU Process Scheduling Algorithms"
    link: "./files/lectures/scheduling.pptx"
    readings:
      - rtitle: "Silberschatz, OS Concepts, Ch. 5"
        rlink: false
      - rtitle: "Love, Linux Kernel Development, Ch. 5-6"
        rlink: false
  - week: "12"
    date: "1"
    title: "Process Scheduling Algorithms in Linux"
    link: "./files/lectures/linuxscheduling.pptx"
    deliverables:
      - dtitle: "Lab: System Calls and Processes in the Linux Kernel Due"
        dlink: "Projects/SyscallProcess"
        points: 100
        rubricpath: "_pages/Projects/proj-syscallprocess.md"
      - dtitle: "Lab: Interprocess Communication via a Mailbox Handed Out"
        dlink: "Projects/Mailbox"
        points: 100
        rubricpath: "_pages/Projects/proj-mailbox.md"
    readings:
      - rtitle: "Linux 2.6 Scheduler (Ars Technica)"
        rlink: "https://archive.arstechnica.com/etc/linux/2003/linux.ars-12242003.html"
      - rtitle: "Silberschatz, OS Concepts, Ch. 20.5"
        rlink: false
      - rtitle: "Love, Linux Kernel Development, Ch. 4"
        rlink: false
  - week: "13"
    date: "0"
    title: "Filesystem Interface and Implementation"
    link: "./files/lectures/filesystems.pptx"
    deliverables:
      - dtitle: "Homework Assignment: FAT File System Handed Out"
        dlink: "Assignments/FAT"
        points: 100
        rubricpath: "_pages/Assignments/asmt-fat.md"
    readings:
      - rtitle: "FAT Booting"
        rlink: "http://www.win.tue.nl/%7Eaeb/linux/fs/fat/fat-1.html"
      - rtitle: "Silberschatz, OS Concepts, Ch. 14-15"
        rlink: false
      - rtitle: "Love, Linux Kernel Development, Ch. 12"
        rlink: false
  - week: "13"
    date: "1"
    title: "Filesystem Interface and Implementation"
    deliverables:
      - dtitle: "Lab: Interprocess Communication via a Mailbox Due"
        dlink: "Projects/Mailbox"
        points: 100
        rubricpath: "_pages/Projects/proj-mailbox.md"
  - week: "14"
    date: "0"
    title: "I/O Systems and Disk Scheduling"
    link: "./files/lectures/diskscheduling.pptx"
    deliverables:
      - dtitle: "Homework Assignment: FAT File System First Draft Due"
        dlink: "Assignments/FAT"
        points: 21
        rubricpath: "_pages/Assignments/asmt-fat.md"
        rubricsection: first_draft
    readings:
      - rtitle: "Silberschatz, OS Concepts, Ch. 11-12"
        rlink: false
      - rtitle: "Love, Linux Kernel Development, Ch. 13"
        rlink: false
  - week: "14"
    date: "1"
    title: "Disk Scheduling Algorithms in Linux"
    link: "./files/lectures/linuxdiskscheduling.pptx"
    readings:
      - rtitle: "Silberschatz, OS Concepts, Ch. 20.7-8"
        rlink: false
    deliverables:
      - dtitle: "Final Exam Due"
        dlink: "Projects/FinalExam"
        points: 100                
        rubricpath: "_pages/Projects/proj-final.md"
  - week: "15"
    date: "0"
    title: "Virtual Memory"
    link: "./files/lectures/virtualmemory.pptx"
    deliverables:
      - dtitle: "Homework Assignment: FAT File System Due"
        dlink: "Assignments/FAT"
        points: 100
        rubricpath: "_pages/Assignments/asmt-fat.md"
    readings:
      - rtitle: "Memory Management"
        rlink: "https://web.archive.org/web/20241006234120/http://www.informit.com/articles/article.aspx?p=336868"
      - rtitle: "Silberschatz, OS Concepts, Ch. 9-10"
        rlink: false
      - rtitle: "Love, Linux Kernel Development, Ch. 11, 14-15"
        rlink: false

university:
  semester: "Spring"
  academicyear: "2023-24"
  fall:
  - kname: "Add Deadline"
    kdate: "2023/09/08"
    kdisplay: true
  - kname: "Mid Semester Grades Posted"
    kdate: "2023/10/13"
    kdisplay: false    
  - kname: "Drop with a W Deadline"
    kdate: "2023/10/25"
    kdisplay: true  
  - kname: "Reading Day"
    kdate: "2023/12/09"
    kdisplay: true     
  - kname: "Finals Week Begins"
    kdate: "2023/12/11"
    kdisplay: false
  - kname: "Finals Week Ends"
    kdate: "2023/12/16"
    kdisplay: false
  spring:
  - kname: "Add Deadline"
    kdate: "2024/01/30"
    kdisplay: true
  - kname: "Mid Semester Grades Posted"
    kdate: "2024/03/01"
    kdisplay: false    
  - kname: "Drop with a W Deadline"
    kdate: "2024/03/20"
    kdisplay: true    
  - kname: "Reading Day"
    kdate: "2024/05/02"
    kdisplay: false    
  - kname: "Finals Week Begins"
    kdate: "2024/05/03"
    kdisplay: false
  - kname: "Finals Week Ends"
    kdate: "2024/05/09"
    kdisplay: false       
  - kname: "Baccalaureate"
    kdate: "2024/05/10"
    kdisplay: false
  - kname: "Commencement"
    kdate: "2024/05/11"
    kdisplay: false 
  fallholidays:
  - date: "2023/10/14"
  - date: "2023/10/15"
  - date: "2023/10/16"
  - date: "2023/10/17"
  - date: "2023/11/22"
  - date: "2023/11/23"
  - date: "2023/11/24"
  - date: "2023/11/25"
  - date: "2023/11/26"
  springholidays:
  - date: "2024/01/15"  
  - date: "2024/03/04"  
  - date: "2024/03/05"  
  - date: "2024/03/06"  
  - date: "2024/03/07"  
  - date: "2024/03/08" 
  
tags:
  - syllabus
  - course
---

Welcome to CS376: Operating Systems!

## Ways to Learn and to Show What You Know

Every topic comes in more than one format. The schedule links the lecture decks (for example [introc.pptx](./files/lectures/introc.pptx)); each unit has a [lab](Labs/Shell) and usually an [assignment](Assignments/Threads) or a [project](Projects/SyscallProcess); and three reference walk-throughs, [GDB and Valgrind](GDBValgrind), [Ubuntu and Docker](UbuntuDocker) and [kernel data structures](KernelDataStructures), explain the tools in text. The free textbooks include [The Little Book of Semaphores](https://greenteapress.com/semaphores/LittleBookOfSemaphores.pdf). For help, there is [office hours](https://cal.com/billmongan/10min) and the course [Teams help room](https://teams.microsoft.com/l/team/19%3A-VHyn6O2G6VnIfcM9tVFRxJvPDXTW8BJ0Dwgw4te7Hw1%40thread.tacv2/conversations?groupId=bddc5e35-58b6-44ec-a9a0-963c03f26de2&tenantId=921f1c03-8689-4e60-a722-f5ea581e00fe).

## Essential Topics

Each topic below is introduced in a lecture and practiced in the labs and assignments. Every lab and assignment names the topic it practices in its Core Concepts note.

| Topic | Lectures | Practice |
| --- | --- | --- |
| C, memory, and debugging | `introc` | [Memory Debugging Lab](Labs/MemoryDebugC), [GDB and Valgrind](GDBValgrind) |
| Files and I/O | `fileio`, `filesystems` | [File I/O Assignment](Assignments/FileIO), [File I/O Lab](Labs/FileIO), [Mini Database](Assignments/MiniDB), [FAT Assignment](Assignments/FAT) |
| Processes and IPC | `shellipc`, `processes` | [Shell Lab](Labs/Shell), [Web Client/Server](Assignments/WebClientServer), [Mailbox Project](Projects/Mailbox) |
| Concurrency and synchronization | `threading`, `mutex`, `semaphores`, `monitors` | [Volatile Lab](Labs/Volatile), [Threaded Programming](Assignments/Threads) |
| Kernel internals | `linuxprocesses` | [System Calls Project](Projects/SyscallProcess), [Mailbox Project](Projects/Mailbox), [Kernel Data Structures](KernelDataStructures) |
| Scheduling | `scheduling` | Lecture only |
| Booting a kernel | Project-led | [Booting a Custom Kernel](Projects/BootingCustomKernel) |
| Virtual memory | `virtualmemory` | The kernel projects |

## Lecture Decks

The decks in the schedule are PowerPoint files. You are responsible for the essential decks: `introc`, `fileio`, `shellipc`, `threading`, `mutex`, `semaphores`, `monitors`, `processes`, `linuxprocesses` (for the kernel projects), `scheduling`, `filesystems` and `virtualmemory`.

These three decks are supplemental. They go deeper on Linux or on disks and are not examinable:

| Deck | Week | Topic |
| --- | --- | --- |
| `linuxscheduling` | 12 | How Linux implements the scheduling algorithms |
| `diskscheduling` | 14 | Disk scheduling algorithms |
| `linuxdiskscheduling` | 14 | Disk scheduling in Linux |
