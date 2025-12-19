# Homework 3 - Mini Bash Shell


## Description
This project implements a simple Mini Bash Shell written in C.
The shell simulates basic behavior of a Unix shell and interacts directly with the operating system kernel using system calls.

## Features
- Infinite shell loop with a fixed prompt
- Command parsing by spaces and tabs
- Built-in commands:
  - exit: terminate the shell
  - cd: change current working directory
- Execution of external commands using fork, exec, and wait
- Command search order:
  1. User HOME directory
  2. /bin
  3. /usr/bin
- Error handling using perror
- Display of process exit code after command execution

## Files
- bash_mini.c - source code
- bash_mini - compiled executable

## Compilation
gcc bash_mini.c -o bash_mini

## Execution
./bash_mini

## Notes
This project was developed according to the official assignment requirements.
High-level system functions such as system() and threads are not used.
