Linux Command Line Shell in C

A custom MiniShell developed in C programming for Linux environments. This project simulates basic functionalities of a Unix shell by executing internal and external commands, handling processes, and managing signals using Linux system calls.

Features
Custom Linux-like shell prompt (PS1)
Execution of internal commands
Execution of external Linux commands
Foreground and background process handling
Signal handling for:
Ctrl + C
Ctrl + Z
Process creation using fork()
Command execution using execvp()
Process monitoring using waitpid()
Background job management using linked lists
Dynamic command parsing
Modular code structure

Technologies Used
C Programming
Linux System Programming
Process Management
Signal Handling
Data Structures (Linked List)
UNIX/Linux System Calls

Project Structure
.
├── main.c
├── commands.c
├── scan_input.c
├── header.h
├── ext_cmd.txt
└── README.md


System Calls Used
fork()
execvp()
wait()
waitpid()
signal()
kill()

How It Works
Displays a custom shell prompt.
Accepts user commands from terminal.
Identifies whether command is:
Internal command
External command
Creates child process using fork().
Executes command using execvp().
Handles signals and background processes.

Compilation
gcc main.c commands.c scan_input.c -o minishell
Run the Program
./minishell
Example Commands
ls
pwd
echo hello
sleep 10
ps

Learning Outcomes
Understanding of Linux shell internals
Hands-on experience with process management
Signal handling in Linux
Command parsing techniques
UNIX system programming concepts
Linked list implementation for job control
Future Improvements
Pipe (|) implementation
Input/Output redirection
Command history
Auto-completion
Multi-level piping
Environment variable support

Author

Developed by Vamsi
