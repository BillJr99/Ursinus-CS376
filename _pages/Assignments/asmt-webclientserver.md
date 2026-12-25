---
layout: assignment
permalink: Assignments/WebClientServer
title: "CS376: Operating Systems - Web Client and Server"

info:
  coursenum: CS376
  purpose: "Write a small web client and web server in C. Sockets are file descriptors, so you practice the same read and write calls on a network connection."
  points: 100
  goals:
    - Explain HTTP request and response structures, including methods, headers, and bodies, through the practical implementation of an HTTP client and server.
    - Use sockets for creating and managing connections between a client and a server.
    - Handle errors in network communication, including interpreting and responding with appropriate HTTP status codes, particularly in server-side operations.
    - Utilize file input/output operations in a networked environment, such as reading and serving files from a server, reinforcing understanding of file handling in conjunction with network programming.
    
  rubric:
    - weight: 7
      description: 'Client command-line arguments: host, page, port (default 80)'
      preemerging: "Host and page are hard-coded."
      beginning: "Some arguments are read from argv and the rest are hard-coded."
      progressing: "All three arguments work, but the default port or the usage message is missing."
      proficient: "The client takes the hostname, the page and an optional port, uses 80 when none is given, and prints a usage message and exits nonzero when arguments are missing."
    - weight: 10
      description: "Client connects with sockets and sends a well-formed GET request"
      preemerging: "The client does not connect."
      beginning: "A connection is made, but the request is not formed as the page shows."
      progressing: "The request is sent and works against a real server, but a header or the blank line is malformed."
      proficient: "The client connects with open_clientfd (or socket and connect) and sends GET page HTTP/1.1 with a Host header and a blank line, with the page and host filled in from the arguments."
    - weight: 7
      description: "Client reads and displays the entire response"
      preemerging: "No response is displayed."
      beginning: "Only the first buffer is printed."
      progressing: "The response prints for small replies, but long replies are cut off."
      proficient: "The client reads until the server closes (or the length is reached) and prints the full response including headers, even for responses larger than one buffer."
    - weight: 10
      description: "Server socket setup and accept loop"
      preemerging: "The server does not listen."
      beginning: "A listening socket is created, but connections are not served properly."
      progressing: "The server serves requests, but handles only one connection and exits, or leaks sockets."
      proficient: "The server takes the port as an argument, listens with open_listenfd (or socket, bind, listen), accepts connections in a loop, serves each one, and closes its connection."
    - weight: 8
      description: 'Tokenizing the HTTP request: verb and path'
      preemerging: "The request is not parsed."
      beginning: "Only the path is used, with no method check."
      progressing: "Method and path are extracted for normal requests, but extra spaces or headers confuse it."
      proficient: "The request line is read and split into the method and the path, the method is validated as GET, and the path maps to a file under the working directory."
    - weight: 10
      description: 'Forming the HTTP response: status line, headers and file contents'
      preemerging: "No file is served."
      beginning: "File contents are sent without a status line or headers."
      progressing: "The file is returned with a status line, but a required header or the blank line is wrong."
      proficient: "A found file is returned with HTTP/1.1 200 OK, a Content-Type header, a blank line and the file's bytes, so a browser or the client shows the file correctly."
    - weight: 8
      description: 'HTTP error responses: 404 and invalid requests'
      preemerging: "Errors are not handled."
      beginning: "An error is printed on the server, but no HTTP error is sent to the client."
      progressing: "404 is sent for missing files, but malformed or non-GET requests are not handled."
      proficient: "A missing file gets HTTP/1.1 404 Not Found, and a non-GET or malformed request gets an appropriate error code (such as 400 or 405) with a short body."
    - weight: 6
      description: 'Error handling: network errors, bad input, cleanup'
      preemerging: "Return values are not checked."
      beginning: "Some return values are checked, and a bad request crashes the server."
      progressing: "Most failures are handled, with one crash or leak left."
      proficient: "Failed connects, reads, writes and file opens print an error and are handled without crashing, and sockets, files and memory are closed or freed."
    - weight: 6
      description: 'Makefile: make, make run, make test, make clean'
      preemerging: "No Makefile is submitted."
      beginning: "One or two targets work; the others are missing or fail."
      progressing: "Three of the four targets work as described."
      proficient: "All four targets work as the Makefile Requirements table says, and make test runs client requests against your server for at least one success and one error status and prints pass/fail output."
    - weight: 5
      description: "Submitted on time"
      preemerging: "Submitted after the deliverable closed (more than 10 days late, or in finals week), or never submitted."
      beginning: "Submitted 4 to 10 days after the due date, so the late penalty of 10% per day is 40% or more."
      progressing: "Submitted 1 to 3 days after the due date, so a late penalty of 10% to 30% applies."
      proficient: "Submitted on or before the due date and time, with no late penalty."
    - weight: 4
      description: "Submission logistics"
      preemerging: "Nothing usable reaches Canvas, or the submission cannot be opened."
      beginning: 'Several directions are not followed: for example the wrong file type, work split across repeated or separate submissions, or the client, the server, the Makefile or the README missing from the submission.'
      progressing: "One submission in the right place, with one small slip, such as a file that needs renaming or a link that does not open."
      proficient: "One Canvas submission in the format the assignment asks for (a zip with the client and server source, the Makefile and the README, and the web files your tests use); every file and link opens on the first try."
    - weight: 6
      description: "Documentation"
      preemerging: "No README, and almost no comments in the code."
      beginning: "The documentation is thin: it restates the code or leaves out how to build and run it."
      progressing: "The documentation covers the main parts and how to build and run, with one gap or unclear passage."
      proficient: "Complete and clear: a README that says how to build and run the client and the server, with example commands and what each response looks like, plus comments at the non-trivial points. It explains what each part does and why."
    - weight: 4
      description: "All required files included"
      preemerging: "Half or more of the required items are missing or will not open."
      beginning: "One or two required items are missing or will not open."
      progressing: "Every required item is present, but one is incomplete, for example an empty section or an unfinished file."
      proficient: 'Every required item is present, complete and opens: the client source, the server source, any makefiles, the README and the test web files.'
    - weight: 3
      description: "Nothing extraneous"
      preemerging: 'The real files are buried in clutter: build output, compiled binaries, virtual environments, large data or old copies.'
      beginning: "Several unneeded items are included, such as object files, core dumps, editor or OS files (.DS_Store, *.swp) or duplicate copies."
      progressing: "One or two stray items are included, for example one compiled binary or a backup file."
      proficient: 'Only the required files are included: no build output, compiled files, core dumps, editor or OS files, duplicate or old copies, large data files, or secrets.'
    - weight: 3
      description: "Organization"
      preemerging: "Files are dumped without structure, or one file mixes unrelated work so a reader cannot find anything."
      beginning: 'A structure exists but is inconsistent: the client and server code is hard to follow, or indentation and formatting change from file to file.'
      progressing: "The layout is clear, with one inconsistency in order, indentation or file placement."
      proficient: "Client and server are in clearly separate files, with the Makefile, README and test pages at the top level; order, indentation and formatting are consistent, and a reader finds each part without asking."
    - weight: 3
      description: "Naming"
      preemerging: "Names are cryptic or misleading (for example a.out, test1, x1, final2), with no convention you can follow."
      beginning: "Many names are unclear, or the convention changes from file to file, and some are cryptic single letters."
      progressing: "Names are descriptive and mostly consistent, with a few exceptions."
      proficient: "Any names the assignment specifies are used exactly; every other name is descriptive and follows one reasonable convention of your choosing, applied consistently, and any commits have meaningful messages."

  readings:
    - rlink: http://csapp.cs.cmu.edu/2e/ics2/code/netp/echoclient.c
      rtitle: CSAPP Echo Client
    - rlink: https://csapp.cs.cmu.edu/3e/ics3/code/include/csapp.h
      rtitle: "csapp.h"
    - rlink: https://csapp.cs.cmu.edu/3e/ics3/code/src/csapp.c
      rtitle: "csapp.c"
    - rlink: https://condor.depaul.edu/glancast/374class/docs/csapp_compile_guide.html
      rtitle: "Compiling with the CSAPP Library"

tags:
  - socket

---

> **Core Concepts.** Sockets are file descriptors too. The `read` and `write` calls from the [File I/O assignment](FileIO) work here, but on a network connection instead of a disk file. The [Kernel Data Structures reference](../KernelDataStructures#part-3-reading-file-data-structures) explains what a descriptor is.

## What to Do

You write two programs: an HTTP client that fetches a page, and an HTTP server that serves files. Work alone. Plan on six to eight hours. Build the client first, and test it against a real site.

### Part 1: HTTP Client

The client sends a GET request and prints the whole response.

1. Accept three command-line arguments: the hostname, the page to request (such as `/index.html`) and the port number. The port defaults to 80 but a custom one is allowed.
2. Connect with a network socket. You may use the CSAPP `open_clientfd()` function. The CSAPP echo client is a good model.
3. Send a request in this format, with the placeholders filled in from the arguments:

```
GET /[page] HTTP/1.1\r\n
Host: [hostname]\r\n
\r\n
```

{:start="4"}
4. Read the server's response until it ends and print it.

Run it like this:

```bash
$ ./httpClient www.example.com /index.html 80
```

### Part 2: HTTP Server

The server listens for connections, reads each GET request, and sends back the file it names.

1. Accept a port number as a command-line argument.
2. Make a listening socket with `socket()` or the CSAPP `open_listenfd()`, then call `accept()` in a loop. The CSAPP echo server is a good model.
3. Read each request, which looks like `GET /path HTTP/1.1\r\n\r\n`. Tokenize it to get the method and the path, and check the method.
4. If the file exists, read it and send its contents. If not, send an error code such as `404 Not Found`. The CSAPP file examples show how to handle descriptors.
5. Send the headers a browser needs, such as `Content-Type`.
6. Handle network errors and malformed requests without crashing.

Run it like this, then fetch from it with your client or a browser:

```bash
$ ./httpServer 8080
```

### Part 3: Makefile

Write one makefile, or one each for the client and server. Every target below must exist.

| Target | What it does |
| --- | --- |
| `make` | Compiles the client and server with no errors. |
| `make run` | Builds if needed and starts the server, or runs the client against it. |
| `make test` | Builds if needed and runs tests, such as client requests for several status codes, printing pass or fail. |
| `make clean` | Removes executables, object files and core dumps. |

## What to Turn In

Make one Canvas submission. You work on your own.

1. One zip file with these at the top level:
   - The client source and the server source.
   - The makefile or makefiles, with the targets above.
   - `README` that says how to build and run both programs and what output to expect.
   - The web files (such as `index.html`) that your tests request.
2. Use the exact names this page gives. Name everything else clearly and the same way throughout.
3. Leave out compiled files, core dumps, editor and OS files (`.DS_Store`, `*.swp`), old copies and large data files. If you submit a GitHub repository, add a `.gitignore` for them.

## How It Is Graded

The rubric at the bottom of this page has one row for each part of the client and server, then rows for turning it in on time, documenting it, including every file, leaving out extras, organization and naming. Read the Proficient column before you submit.

## Self-Check

- Fetch a page from a real site with your client and compare it to what a browser shows.
- Start your server, then fetch an existing file and a missing one. You should get the file, then a `404`.
- Send a malformed request with `nc`. The server should not crash.
- `make clean` leaves only your source files.
