#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
#include "shell.h"
#include <time.h>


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

int execute_command(const char *command, int *status, long *exec_time_ms) {
    if (command[0] == '\0') {
        return 0;
    }
    
    struct timespec start;
    struct timespec end;
	/* Use CLOCK_MONOTONIC so system clock adjustments cannot skew elapsed time */
    clock_gettime(CLOCK_MONOTONIC, &start);
    pid_t pid = fork();

    if (pid == 0) {
        execlp(command, command, (char *)NULL);
        /* Only reached if execlp fails; _exit avoids flushing parent buffers twice */
        perror(command);
        _exit(EXIT_FAILURE);
    } else if (pid > 0) {
        wait(status);
        clock_gettime(CLOCK_MONOTONIC, &end);
        *exec_time_ms = (end.tv_sec - start.tv_sec) * MS_PER_SEC
                      + (end.tv_nsec - start.tv_nsec) / NS_PER_MS;
        return 1;
    } else {
        perror("fork");
        return 0;
    }
}
