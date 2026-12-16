#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
#include "shell.h"


ssize_t read_command(char *buffer, size_t max_len) {
    ssize_t bytes_read = read(STDIN_FILENO, buffer, max_len - 1);

    if (bytes_read > 0) {
        if (buffer[bytes_read - 1] == '\n') {
            buffer[bytes_read - 1] = '\0';
        } else {
            buffer[bytes_read] = '\0';
        }
    }
    return bytes_read;
}

void execute_command(const char *command) {
    if (command[0] == '\0') {
        return;
    }

    pid_t pid = fork();

    if (pid == 0) {
        execlp(command, command, (char *)NULL);
        perror(command);
        _exit(EXIT_FAILURE);
    } else if (pid > 0) {
        wait(NULL);
    } else {
        perror("fork");
    }
}
