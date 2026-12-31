// wish.c – a very simple Unix shell that runs programs from /bin with their arguments
// Structure of splitting and main similar to:
// https://www.geeksforgeeks.org/c/making-linux-shell-c/ (cited 31.12.2026)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>   // fork, execv, access, write
#include <sys/wait.h> // wait

#define MAX_ARGS 100 // max number of args in a line, including NULL at end

// splits the line into words at spaces and tabs and stores them in list of args. Returns word count, list of args ends with NULL for execv.
int splitLine(char *line, char *args[])
{
    int count = 0;

    char *word = strtok(line, " \t"); // using strtok to parse first word at a space or tab

    while (word != NULL && count < MAX_ARGS - 1)
    {
        args[count] = word;
        word = strtok(NULL, " \t"); // next word in the same line
        count++;
    }
    args[count] = NULL;

    return count;
}

// prints an error message to standard error
void printError(char *message)
{
    write(STDERR_FILENO, message, strlen(message));
}

// fork + execv + wait pattern based on the course book ch 5:
// https://pages.cs.wisc.edu/~remzi/OSTEP/cpu-api.pdf

// runs the program args[0] from /bin and waits until it has finished
void runProgram(char *args[])
{
    char full_path[1024];
    snprintf(full_path, sizeof(full_path), "/bin/%s", args[0]);

    if (access(full_path, X_OK) != 0)
    {
        printError("wish: command not found\n");
        return;
    }

    // copy shell process -> child process.
    // "On success, the PID of the child process is returned in the parent, and 0 is returned in the child.
    // On failure, -1 is returned in the parent, no child process is created ..."" source: man 2 fork
    pid_t pid = fork();

    // if fork failed, print error and return
    if (pid < 0)
    {
        printError("wish: fork failed\n");
        return;
    }

    // execv replaces child process with the program, the lines after execv run only if it failed
    if (pid == 0)
    {
        execv(full_path, args);
        printError("wish: cannot run program\n");
        exit(1);
    }

    wait(NULL); // parent (the shell) waits until the program has finished, where pramater NULL means the child's exit status is not needed
}

int main(int argc, char *argv[])
{
    // batch mode not implemented so the shell takes no arguments
    if (argc > 1)
    {
        printError("wish: batch mode not supported\n");
        exit(1);
    }

    char *line = NULL;      // buffer for one line
    size_t buffer_size = 0; // size of abovementioned buffer

    while (1) // runs until exit
    {
        printf("wish> ");
        fflush(stdout);

        // read line, end of input (ctrl + D) exits
        if (getline(&line, &buffer_size, stdin) == -1)
        {
            exit(0);
        }

        // remove the newline at the end of the line
        if (line[strlen(line) - 1] == '\n')
        {
            line[strlen(line) - 1] = '\0';
        }

        char *args[MAX_ARGS];
        int count = splitLine(line, args);

        // pass and repeat prompt at empty line
        if (count == 0)
        {
            continue;
        }

        // built-in command exit, which takes no arguments
        if (strcmp(args[0], "exit") == 0)
        {
            if (count > 1)
            {
                printError("wish: exit takes no arguments\n");
                continue;
            }
            exit(0);
        }

        // run other commands as programs from /bin
        runProgram(args);
    }

    return (0);
}
