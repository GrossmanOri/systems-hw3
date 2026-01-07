# Homework 3 - Mini Bash Shell

## Overview
This project implements a simple Mini Bash Shell written in C.
The goal of the assignment is to understand how a Unix shell works internally
by interacting directly with the operating system using system calls.

The shell runs in an infinite loop, receives commands from the user, parses
them into arguments, and executes them using fork, exec, and wait.
Basic built in commands are also supported.

## Development Environment
- Operating System: Linux (WSL on Windows or native macOS terminal)
- Compiler: gcc
- Language: C
- Tools: bash terminal

## Compilation

gcc bash_mini.c -o bash_mini

## Execution

./bash_mini

After execution, the shell displays a prompt and waits for user commands.

## Program Objectives
- Implement a basic shell loop.
- Parse user input into commands and arguments.
- Support built in shell commands.
- Execute external programs using system calls.
- Search for executable commands in predefined directories.
- Handle errors and process termination correctly.

## Functional and Technical Requirements Compliance

### Shell Loop
The program runs inside an infinite loop that:
- Prints a fixed prompt to standard output.
- Reads a full line of input from the user.
- Parses the input into arguments.
- Executes the command or handles it as a built in command.

The loop continues until the user enters the exit command or an end of file
condition occurs.

### Input Handling
User input is read using fgets into a fixed size buffer.
The newline character at the end of the input is removed before processing.

Empty input lines are ignored and do not cause any action.

### Command Parsing
The input line is parsed using whitespace as delimiters.
The parsing logic splits the input into tokens and stores them in an array of
arguments suitable for exec system calls.

The arguments array is always terminated with a NULL pointer as required by
execv.

### Built in Commands

#### exit
If the user enters exit, the shell terminates gracefully and returns control
to the operating system.

#### cd
The cd command changes the current working directory of the shell process.
If no argument is provided, an error message is printed.
If changing the directory fails, the error is reported using perror.

The cd command is handled inside the shell process itself and is not executed
using fork and exec.

### Executable Command Search
For commands that are not built in, the shell attempts to locate an executable
file using the following search order:
1. The user's HOME directory
2. /bin
3. /usr/bin

For each location, the shell constructs a possible path and checks whether the
file exists and has execute permissions using stat.

If no executable is found, an error message indicating an unknown command is
printed.

### Process Creation and Execution
When a valid executable command is found:
- The shell creates a child process using fork.
- The child process executes the command using execv.
- If execv fails, an error message is printed and the child process exits.

The parent process waits for the child process to terminate using wait.

### Process Termination Handling
After the child process finishes execution:
- The shell checks the exit status.
- If the process exited normally, the exit code is printed to the user.

This allows the user to see whether the command completed successfully.

### Error Handling
All critical operations are checked for errors, including:
- Directory changes
- Process creation
- Command execution

Errors are reported using perror or clear error messages printed to standard
error.

### Single Process Shell Design
The shell itself runs as a single process.
Each external command is executed in a separate child process created using
fork.
No multi threading or background execution is used.

## Program Flow Description
1. Display shell prompt.
2. Read user input.
3. Remove newline character.
4. Parse input into arguments.
5. Check for built in commands.
6. Search for executable command path.
7. Fork a child process.
8. Execute the command in the child process.
9. Wait for child process to terminate.
10. Print exit status.
11. Return to prompt.

## Files in Repository
- bash_mini.c : source code
- bash_mini : compiled executable
- README.md : this document

## Limitations
- The shell does not support pipes, redirection, or background execution.
- Environment variables are not expanded.
- Command history is not implemented.
- Only a fixed set of search directories is supported.

## Conclusion
This project demonstrates the basic structure and behavior of a Unix shell.
It provides hands on experience with process creation, command execution, and
interaction with the operating system using system calls.
The implementation follows the assignment requirements and focuses on clarity,
correctness, and simplicity.

