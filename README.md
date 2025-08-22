# Custom Shell User Manual

## Overview
This custom shell allows users to interact with the system using basic commands. It supports commands such as `cd`, `pwd`, `echo`, and `history`. The shell maintains a history of the last 20 commands entered by the user, which can be viewed anytime.

## Commands

### 1. `cd` (Change Directory)
- **Usage**: `cd <directory>`
- **Description**: Changes the current working directory to the specified directory.
- **Examples**:
  - `cd `: Changes to the home directory.
  - `cd /path/to/directory`: Navigates to the specified directory.
  - `cd ..`: Moves up one directory level.
  - `cd ~`: Changes to the home directory.

### 2. `pwd` (Print Working Directory)
- **Usage**: `pwd`
- **Description**: Displays the current working directory.
- **Examples**:
  - Simply typing `pwd` will print the path of the current directory you are in.

### 3. `echo`
- **Usage**: `echo <string>`
- **Description**: Prints the provided string to the terminal.
- **Examples**:
  - `echo Hello, World!`: Outputs `Hello, World!` to the terminal.
  - `echo "This    is a custom shell."`: Outputs `"This is a custom shell."` to the terminal.

### 4. `history`
- **Usage**: `history`
- **Description**: Displays the history of the last 20 commands entered by the user.
- **Examples**:
  - Simply typing `history` will show the list of previous commands along with their order.

### 5. `exit`
- **Usage**: `exit`
- **Description**: Exits the custom shell.
- **Examples**:
  - Typing `exit` will terminate the shell session.

## Additional Features

- **Command History**: The shell maintains a history of the last 20 commands. The most recent command is stored at the end of the history list. If you enter the same command consecutively, only the first occurrence is kept in history.
- **Persistent History**: Command history is stored in a file named `history.txt` located in the current working directory. The history is loaded at the start of the shell and written back upon exiting.

## Notes
- **Error Handling**: If an unrecognized command is entered, the shell will output an error message indicating that the command was not found.