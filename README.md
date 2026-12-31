# Project 3: Unix Shell – wish.c

A very simple Unix shell named wish (short for Wisconsin Shell). Solution to the third practice project in the course CT30A3370 Käyttöjärjestelmät ja systeemiohjelmointi, named Project 3: Unix Shell. **Not implemented parts of the assingment are batch mode, the built-in commands `cd` and `path`, redirection with `>` and parallel commands with `&`. The shell also only looks for programs in `/bin`.** Written in C with only the standard library and the system calls `fork()`, `execv()`, `wait()`, `access()` and `write()`.

## Requirements

- C compiler gcc
- Linux

or

- C compiler clang (run with the gcc command)
- macOS

tested with both, macOS in usage screenshots.

## Compiling

```
gcc -Wall -Werror -o wish wish.c
```

## Usage

Run the commands from repo root. The shell is started without arguments:

```
./wish
```

The shell prints the prompt `wish> ` and waits for a command. Commands are programs from `/bin`, given with or without arguments, for example `ls`, `ls -la` or `echo hello world`. After the program has finished, the prompt is printed again. Empty lines and lines with only spaces or tabs just print the prompt again. The shell is closed with the built-in command `exit` or with `ctrl + D`.

![usage screenshot](screenshots/usage.png)

## Logic

The shell reads one line at a time with `getline()`, which allocates memory for and grows its own buffer, so the line length is not limited. The line is split into words at spaces and tabs with `strtok()`, and the words are stored in a list of arguments that ends with NULL. One command can have at most 99 words.

If the command is not the built-in `exit`, the shell builds the program's location from `/bin` and the command name, for example `/bin/ls`, and checks with `access()` that the program exists and that it can be run. Then `fork()` makes a copy of the shell process which is called the child. In the child, `execv()` replaces the process with the program and gives it the arguments. The shell itself waits with `wait()` until the program has finished, and then prints the prompt again.

## Error handling

Errors are printed to standard error with `write()`, and after an error the shell continues and prints the prompt again. Error situations accounted for:

- shell is started with arguments: `wish: batch mode not supported` and the shell exits with code 1
- command is not found in `/bin`: `wish: command not found`
- `exit` is given arguments: `wish: exit takes no arguments`
- `fork()` fails: `wish: fork failed`
- `execv()` fails: `wish: cannot run program`

![errors screenshot](screenshots/errors.png)

## Testing

The shell was tested with commands with and without arguments, empty lines and lines with only spaces and tabs, an unknown command (`doesnotexist`), `exit` with and without arguments, and closing the shell with `ctrl + D`.

## Credits

Made by Aino Pöyhönen, reference code linked in comments if closely applied.
