# Simple Shell Implementation

A simple shell implementation in C++ that provides essential shell functionality including built-in commands, I/O redirection, piping, background processes, and signal handling.

## Features

### Built-in Commands
- **cd** - Change directory with support for home directory navigation
- **echo** - Display text output
- **pwd** - Print current working directory
- **ls** - List directory contents with `-a` (show all) and `-l` (long format) options
- **history** - Display command history (last 10 commands by default, configurable up to 20)
- **search** - Recursively search for files/directories in current directory
- **pinfo** - Display process information (status, memory, executable path)
- **exit** - Exit the shell

### Advanced Features
- **I/O Redirection**
  - Input redirection: `command < input.txt`
  - Output redirection: `command > output.txt`
  - Append redirection: `command >> output.txt`
- **Piping** - Chain commands together: `command1 | command2 | command3`
- **Background Processes** - Run commands in background using `&`
- **Signal Handling**
  - Ctrl+C (SIGINT) - Terminate foreground processes
  - Ctrl+Z (SIGTSTP) - Stop foreground processes
  - Ctrl+D (EOF) - Exit shell gracefully
- **Command History** - Persistent history stored in `~/history.txt` (max 20 commands)

## Project Structure

```
AOS/2025201028_Assignment2/
├── Makefile                # Compile and clean build
├── main.cpp                # Main shell loop and command parsing
├── include/                # Header files
│   ├── generic.h           # Global variables and structures
│   ├── cd.h                # Change directory
│   ├── echo.h              # Echo command
│   ├── pwd.h               # Print working directory
│   ├── ls.h                # List directory contents
│   ├── history.h           # Command history management
│   ├── background.h        # Background process handling
│   ├── search.h            # File/directory search
│   ├── ioredirection.h     # I/O redirection and piping
│   ├── pipe.h              # Pipe handling
│   └── custom_signal.h     # Signal handling
└── lib/                    # Implementation files
    ├── generic.cpp         # Global utilities and prompt
    ├── cd.cpp              # Directory navigation
    ├── echo.cpp            # Text output
    ├── pwd.cpp             # Working directory display
    ├── ls.cpp              # Directory listing
    ├── history.cpp         # History management
    ├── background.cpp      # Process execution
    ├── search.cpp          # Recursive file search
    ├── ioredirection.cpp   # I/O redirection and piping
    ├── pinfo.cpp           # Process information
    └── custom_signal.cpp   # Signal handlers

```

## Compilation

```bash
# Compile using Makefile
make

# Clean Build files
make clean
```

## Usage

### Starting the Shell
```bash
./terminal_app
```

The shell will display a prompt in the format: `username@hostname:current_directory> `

### Basic Commands
```bash
# Change directory
cd /path/to/directory
cd ~                    # Go to home directory
cd                      # Go to home directory

# List files
ls                      # Basic listing
ls -a                   # Show all files (including hidden)
ls -l                   # Long format (incomplete implementation)
ls -al                  # Combined flags

# Print working directory
pwd

# Echo text
echo Hello World

# Search for files/directories
search filename

# View command history
history                 # Show last 10 commands
history 5              # Show last 5 commands

# Process information
pinfo                   # Current process info
pinfo 1234             # Specific process ID

# Exit shell
exit
```

#### I/O Redirection
```bash
# Input redirection
wc < input.txt

# Output redirection
ls > files.txt

# Append output
echo "new line" >> files.txt
```

#### Piping
```bash
# Chain commands
ls | grep txt | wc -l
cat file.txt | sort | uniq
```

#### Background Processes
```bash
# Run in background
sleep 10 &
long_running_command &
```

#### Signal Handling
- **Ctrl+C**: Kills the currently running foreground process
- **Ctrl+Z**: Stops the currently running foreground process
- **Ctrl+D**: Exits the shell gracefully

## Implementation Details

### Global Variables
- `cwd`: Current working directory
- `hostname`: System hostname
- `home`: Home directory path
- `username`: Current user
- `foreground_pid`: PID of current foreground process
- `background`: Flag for background execution
- `redirect`: Flag for I/O redirection
- `isPipe`: Flag for pipe operations

### Command Parsing
The shell parses input commands and handles:
- Space, semicolon, and tab delimiters
- Background process detection (`&`)
- I/O redirection operators (`<`, `>`, `>>`)
- Pipe operators (`|`)

### Process Management
- Fork-exec model for command execution
- Proper signal handling for process control
- Wait/waitpid for process synchronization
- Background process tracking

### History Management
- Stores up to 20 commands in memory
- Persistent storage in `~/history.txt`
- Circular buffer implementation for efficiency

## Limitations

1. Auto completion not implemented
2. Up/down arrow support not provided
3. Limited error handling for some edge cases
4. No support for complex shell scripting features

## System Requirements

- Linux/Unix-like operating system
- GCC compiler with C++11 support
- Standard POSIX libraries

## Author

- Assignment 2 - Advanced Operating Systems
- Name - Yashwanth B K
- Roll No: 2025201028