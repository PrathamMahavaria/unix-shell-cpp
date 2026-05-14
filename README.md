# Unix Shell Implementation

A Unix-like shell implemented in C++ using POSIX system calls and GNU Readline.

This project was built as part of the CodeCrafters "Build Your Own Shell" challenge and implements core shell functionality including command parsing, process management, redirection, history persistence, and command auto-completion.

---

## Features

### Shell Core
- REPL-based interactive shell
- External command execution using:
  - `fork()`
  - `execvp()`
  - `waitpid()`
- PATH-based executable resolution

### Built-in Commands
- `cd`
- `pwd`
- `type`
- `history`
- `exit`

### Command Parsing
- Single quotes `'`
- Double quotes `"`
- Escape sequences `\`

### Redirection
- Standard output redirection:
  - `>`
  - `>>`
- Standard error redirection:
  - `2>`
  - `2>>`

### History
- Interactive history navigation
- Persistent history using `HISTFILE`
- History read/write/append support:
  - `history -r`
  - `history -w`
  - `history -a`

### Auto-completion
- TAB-based command completion
- Executable completion by scanning PATH directories
- GNU Readline integration

---

## Technologies Used

- C++
- POSIX System Calls
- GNU Readline
- Linux/macOS Terminal APIs

---

## Build Instructions

### Requirements

- g++
- GNU Readline
- CMake (optional)

### Install Readline

Ubuntu/Debian:

```bash
sudo apt install libreadline-dev
```

macOS (Homebrew):

```bash
brew install readline
```

---

## Build

```bash
g++ src/main.cpp -lreadline -o shell
```

---

## Run

```bash
./shell
```

---

## Example Commands

```bash
echo hello
pwd
ls
cat file.txt

echo hello > output.txt
cat missing.txt 2> errors.txt

history
history 5
```

---

## Concepts Learned

- Process creation and execution
- File descriptors and `dup2()`
- Environment variables
- Terminal interaction
- Command parsing
- Interactive shells
- History management
- Dynamic executable discovery
- POSIX APIs

---

## Future Improvements

- Pipeline support (`|`)
- Background jobs (`&`)
- Signal handling (`Ctrl+C`)
- Wildcard expansion
- Alias support