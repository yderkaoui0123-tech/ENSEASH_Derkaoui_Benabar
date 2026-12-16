#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
#include "shell.h"


ssize_t read_command(char *buffer, size_t max_len) {
	/* Reserve 1 byte for the null terminator to prevent buffer overflow */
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

int execute_command(const char *command, int *status) {
    if (command[0] == '\0') {
        return 0;
    }

    pid_t pid = fork();

    if (pid == 0) {
        execlp(command, command, (char *)NULL);
        /* Only reached if execlp fails; _exit avoids flushing parent buffers twice */
        perror(command);
        _exit(EXIT_FAILURE);
    } else if (pid > 0) {
        wait(status);
        return 1;
    } else {
        perror("fork");
        return 0;
    }
}
