# Operating Systems Practice (C/C++)

Coursework exercises from Operating Systems, developed during undergraduate study. This repository organizes standalone lab and assignment programs for process creation, scheduling, synchronization, memory management and deadlock handling. Two Java threading exercises are included because they were part of the same assignment.

## Contents

| Section | Topics | Exercises |
| --- | --- | ---: |
| Labs 6 | fork, wait, process relationships | 6 |
| Labs 13 | resource allocation and deadlock | 6 |
| Labs 15 | memory allocation and page-replacement simulation | 2 |
| Labs 16 | threading, synchronization, resource allocation | 4 |
| Assignment 4 | concurrent computation, searching, POSIX threads and Java threads | 4 |
| Assignment 5 | CPU scheduling | 2 |
| Assignment 6 | thread synchronization and producer/consumer | 2 |
| Assignment 7 | deadlock and resource allocation | 1 |

Each source file is a standalone program rather than part of a single application. The published Bash student-management and OS Simulator projects are separate.

## Local run setup

Clone the repository (or download its ZIP and open the extracted folder):

```sh
git clone https://github.com/fahadjavaid114/Operating-Systems-C-cpp-Practice.git
cd Operating-Systems-C-cpp-Practice
```


Use Linux or WSL with GCC/G++ (POSIX thread and process APIs). For example:

```sh
gcc -std=gnu11 -pthread labs/06/exercise-01.c -o /tmp/os-practice
g++ -std=c++17 -pthread assignments/05/exercise-01.cpp -o /tmp/os-scheduling
```

After reviewing an exercise, execute its compiled binary in an isolated practice environment, for example `/tmp/os-practice`. Some exercises require input or demonstrate scheduling and synchronization behavior. Run in a disposable environment rather than on a production host. A retained Windows-specific pause call may not work on Linux.

The optional Java exercises require a JDK; compile each with `javac` using its original class filename.

## Validation

The C/C++ programs were syntax-checked individually with GCC/G++ on Linux. This does not establish correctness of scheduling output, deadlock behavior, synchronization or runtime compatibility. Java source was recovered but not compiled because a JDK was unavailable.

## Source and scope

Collected by Fahad Javaid. The source was recovered from the original lab and assignment submissions in BCS-4B. Program text was extracted from Word paragraphs in document order, stripping exercise-number labels and unrelated explanatory prose. The two standalone assignment-5 source files are represented by their equivalent document programs (one standalone copy was commented out and the other was a whitespace-only duplicate). Screenshot-only material, unrelated project code, and private identifiers are excluded. Source snapshots retain the original student implementation rather than silently fixing behavior; an Assignment 7 PDF was not independently transcribed, as it was image-heavy and its code could not be verified without guessing.
