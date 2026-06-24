# Simple Bash Utilities

Implementation of simplified versions of the Unix `cat` and `grep` utilities in C.

The project focuses on low-level text processing, command-line argument parsing, file handling, and reproducing the behavior of standard GNU/Linux console tools.

## Features

### s21_cat

Implemented support for:

* `-b` (`--number-nonblank`) — number non-empty output lines
* `-e` — display end-of-line markers (`$`)
* `-E` — display end-of-line markers without `-v`
* `-n` (`--number`) — number all output lines
* `-s` (`--squeeze-blank`) — suppress repeated empty lines
* `-t` — display tab characters as `^I`
* `-T` — display tab characters without `-v`

### s21_grep

Implemented support for:

* `-e` — pattern specification
* `-i` — case-insensitive search
* `-v` — invert match
* `-c` — count matching lines
* `-l` — print matching file names
* `-n` — print line numbers
* `-h` — suppress file name prefixes
* `-s` — suppress error messages
* `-f` — read patterns from file
* `-o` — print only matching parts of lines

The utility also supports combinations of command-line flags.

## Technical Details

* Language: C11
* Compiler: GCC
* Build system: Makefile
* Regular expressions: POSIX `regex`
* Development style: structured programming
* Tested against the behavior of standard GNU `cat` and `grep`

## Build

```bash
make s21_cat
make s21_grep
```

## Usage

### cat

```bash
./s21_cat [OPTIONS] file.txt
```

Example:

```bash
./s21_cat -n file.txt
```

### grep

```bash
./s21_grep [OPTIONS] pattern file.txt
```

Example:

```bash
./s21_grep -in "error" logfile.txt
```

## Learning Objectives

This project was completed to practice:

* command-line utility development;
* file processing in C;
* argument parsing;
* regular expression handling;
* code modularization and reuse;
* testing and compatibility with existing Unix tools.
