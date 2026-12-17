---
layout: assignment
permalink: Assignments/WebClientServer
title: "CS376: Operating Systems - Web Client and Server"

info:
  coursenum: CS376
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
      description: 'Robust error handling: network errors, bad input, cleanup'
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
      preemerging: "No README, and the code has almost no comments."
      beginning: 'The documentation is present but thin: it restates the code or leaves out how to build and run it (expected: a README that says how to build and run the client and the server, with example commands and what each response looks like, plus comments at the non-trivial points).'
      progressing: 'Documentation covers the main parts and how to build and run, with one gap or unclear passage (expected: a README that says how to build and run the client and the server, with example commands and what each response looks like, plus comments at the non-trivial points).'
      proficient: 'Complete and clear: a README that says how to build and run the client and the server, with example commands and what each response looks like, plus comments at the non-trivial points. It says what each part does and why, how to build and run, and what output to expect.'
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
      preemerging: "Names ignore the assignment and the style guide (for example a.out, test1, x1, final2)."
      beginning: "Many names are unclear or ignore what the assignment asks for (client and server programs named for their roles and functions named for what they do), and some are cryptic single letters."
      progressing: "Names follow the assignment and are descriptive, with a few exceptions."
      proficient: "Names follow the assignment exactly (client and server programs named for their roles and functions named for what they do), identifiers are descriptive and in one consistent style, and any commits have meaningful messages."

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

## Assignment: Building an HTTP Client and Server

## Overview

> **Core Concepts - why this matters.** This assignment reinforces the essential OS topics of *interprocess communication over sockets*, *the client-server model*, and *the system-call interface to the network stack* (`socket`, `bind`, `listen`, `accept`, `connect`, `read`/`write`). Sockets are file descriptors too, so the same `read`/`write` and file-descriptor concepts from the [File I/O assignment](FileIO) and the [Kernel Data Structures reference](../KernelDataStructures#part-3-reading-file-data-structures) apply directly here - you are just reading and writing to a network endpoint instead of a disk file.

In this assignment, you will develop a basic HTTP client and a corresponding HTTP server. This exercise aims to deepen your understanding of HTTP protocols, network sockets, and the client-server model. By the end of this assignment, you will have a functional understanding of HTTP headers, bodies, and error codes, along with practical experience in handling network communications.

---

## Part 1: HTTP Client

### Objective

Your task is to create an HTTP client that sends a GET request to a specified web server and displays the server's response.

### Requirements

1. **Command-Line Arguments**: Your program should accept command-line arguments for:
   - The hostname of the web server.
   - The page to request (e.g., `/index.html`).
   - The port number (default to 80, but allow custom ports).

2. **Network Sockets**: Utilize network sockets to establish a connection with the server. You can use the CSAPP `open_clientfd()` function for this purpose.

3. **HTTP Request Format**: Construct and send an HTTP GET request in the following format:

```
GET /[page] HTTP/1.1\r\n
Host: [hostname]\r\n
\r\n
```

Ensure that the `[page]` and `[hostname]` placeholders are replaced with the appropriate command-line arguments.

4. **Response Handling**: Read and display the entire response from the server.

5. **Reference**: Use the CSAPP echo client as a guide for handling network communications.

### Example Usage

```bash
$ ./httpClient www.example.com /index.html 80
```

## Part 2: HTTP Server

### Objective

Develop an HTTP server that listens for connections, processes GET requests, and serves the requested files.

### Requirements

1. **Command-Line Argument**: The server should accept a port number as a command-line argument.

2. **Socket Creation and Listening**: Use `socket()` or CSAPP `open_listenfd()` to create a listening socket. The server should continuously listen for incoming connections using `accept()`.

3. **Request Processing**:
   - The server should read HTTP requests of the form `GET /path HTTP/1.1\\r\\n\\r\\n`.
   - Tokenize the request string to extract the HTTP method (verb) and the requested path.
   - Validate the HTTP method and handle the request accordingly.

4. **Response Handling**:
   - If the file exists, read the file and send its contents back to the client.
   - If the file does not exist, send an appropriate HTTP error code, such as `404 Not Found`.

5. **File Operations**: Refer to the CSAPP file read/write examples for handling file descriptors.

6. **Reference**: Use the CSAPP echo server as a template for managing connections and requests.

### Example Usage

```bash
$ ./httpServer 8080
```

### Additional Guidelines
- **Error Handling:** Implement robust error handling for both client and server, including handling network errors and malformed requests.
- **HTTP Headers and Bodies:**
  - **Client:** Ensure proper formatting of the HTTP request headers.
  - **Server:** Include necessary headers in the response, such as Content-Type.
- **HTTP Error Codes:** The server should be able to handle common HTTP errors, such as 404 Not Found.

## Part 3: Makefile

Provide a makefile (or two) to build and run your client and server.

### Makefile Requirements

Your submission must include a `Makefile` supporting the following standard targets (you may split these across separate client/server makefiles, but every target below must exist):

| Target       | What it must do                                                                    |
| ------------ | ---------------------------------------------------------------------------------- |
| `make`       | Compile the client and server with no errors.                                       |
| `make run`   | Build if needed and launch the server (and/or run the client against it).           |
| `make test`  | Build if needed and run your test cases (e.g., client requests against your server for several status codes), printing observable pass/fail output. |
| `make clean` | Remove all executables, object files, and core dumps so a fresh `make` starts clean.|

## What to Turn In

Make one Canvas submission for this assignment. You work on your own unless the page says otherwise.

1. A single zip file named `webclientserver-<lastname>.zip`, with the files below at one level (no extra enclosing folders):
   - The client source and the server source
   - `Makefile` (or one makefile each for the client and server) with the targets in the Makefile Requirements table above
   - `README` that says how to build and run both programs and what output to expect
   - The web files (for example `index.html`) that your tests request
2. Name your files as this page directs. Where the page gives no name, use `webclientserver-<lastname>`, for example `webclientserver-mongan.zip`.
3. Leave out build output and compiled files (object files, executables, core dumps), editor and OS files such as `.DS_Store` and `*.swp`, old copies, and large data files. If you submit a GitHub repository instead of a zip, add a `.gitignore` for these files.
