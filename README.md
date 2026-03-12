# Minishell

A minimal Unix shell written in C, developed as part of the 42 School curriculum.  
The goal of this project is to recreate the behavior of Bash by implementing a command-line interpreter supporting pipes, redirections, environment variables, and built-in commands.

This project focuses on process management, file descriptors, parsing, and low-level system calls.

## Features

- Prompt display
- Command execution
- PATH resolution
- Pipes `|`
- Redirections `< > >> <<`
- Environment variables `$VAR`
- Exit status `$?`
- Signal handling (Ctrl+C, Ctrl+D, Ctrl+\)
- Built-in commands
- Error handling
- Multiple commands in pipeline

## Built-in Commands

- echo
- cd
- pwd
- export
- unset
- env
- exit

Builtins are executed inside the shell process without creating a new process.

## Project Structure

```
src/
parser/
executor/
builtins/
signals/
utils/

include/

Makefile
```

## Build

```bash
make
```

Clean

```bash
make fclean
```

## Run

```bash
./minishell
```

Example

```bash
minishell$ ls -l | grep .c > files.txt
```

## Allowed Functions

This project uses low-level POSIX functions:

- fork
- execve
- pipe
- dup / dup2
- wait / waitpid
- open / read / write / close
- signal / sigaction
- getenv
- readline

The implementation respects the restrictions defined in the 42 subject.

## Learning Goals

- Unix processes
- File descriptors
- Parsing and tokenization
- Shell architecture
- Signals handling
- Memory management
- System calls
- Error handling

## Notes

This shell is not a full Bash implementation.  
Only the mandatory features from the 42 subject are supported.

## Author

Abdellah Marouf  
Morocco  
https://github.com/amarouf-dev
